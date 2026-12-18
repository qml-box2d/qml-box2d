# Port the QML plugin to Box2D 3.2.0

Start after the Qt 6.5 baseline lands. Bring the branch up to date with
master before changing the submodule. Keep the 2.4.2 build available as a
reference for the tests and demos.

Target [v3.2.0](https://github.com/erincatto/box2d/tree/v3.2.0) at
`178495ba`. Use the [3.2 release notes](https://github.com/erincatto/box2d/blob/v3.2.0/docs/release_notes_v320.md)
and [tagged C API](https://github.com/erincatto/box2d/tree/v3.2.0/include/box2d)
when an older migration guide disagrees.

## Proposed QML contract

Keep the URI, coordinates, units and supported type names. Use
`import Box2D 3.0` for the breaking changes. Update the version together in
`box2dplugin.cpp`, CMake, `examples/main.cpp` (including `qmlProtectModule`),
tests and demos. Keep the 2.x plugin available from its own release.

Settle these changes before porting the dependent examples.

| Current API | Proposed replacement |
| --- | --- |
| Velocity and position iterations | `World.subStepCount`, initially 4 at 60 Hz. Keep `timeStep`, manual stepping and `stepped`. |
| `autoClearForces`, `clearForces()` | Apply sustained forces once per step. Remove the manual clearing API. |
| Mutable `Contact`, `preSolve`, `postSolve` | Keep fixture begin/end signals. Use surface materials for the conveyor and separate read-only hit data for impacts. A hit does not represent every solver pass. |
| Spring stiffness and damping | Expose hertz, damping ratio and enable flags. Use the existing frequency and ratio arguments in the demos. |
| `MouseJoint`, `FrictionJoint` | Use a motor joint with a moving anchor for dragging and capped zero target velocities for drag. Test both before retiring the old types. |
| `GearJoint`, `PulleyJoint` | No direct 3.2 equivalents. Propose retiring these types and demos. Decide whether either needs a separate constraint implementation before release. |

## Implementation order

1. **Capture behavior on 2.4.2.** Extend `tests/tst_box2d.qml` with
   coordinate round trips at two pixel scales, sleeping and teleporting,
   contact and sensor pairs, destruction from signal handlers, filter
   changes and ray clipping. Keep the wheel ramp, distance release, weld,
   mouse drag and high DPI checks. Record tolerances in scene units.

2. **Build a falling box first.** Switch the submodule with the first
   working vertical slice. Require CMake 3.22 and C17 for the engine.
   Keep the plugin in C++17. Use `box2d::box2d` for both bundled and
   system builds, require 3.2.0 for system packages and update Debian and
   RPM dependencies. Teach Qbs to build `src/*.c` with the upstream
   compiler settings. Start with single precision and one worker.
   Verify a world, body and box can step and be destroyed on both Qt
   versions before porting the remaining types.

3. **Own lifetimes in the world.** Replace native pointers, body-list
   traversal and destruction listeners with IDs and a per-world registry
   of guarded QObjects. Initialize definitions with `b2Default...Def()`.
   Invalidate attached shapes and joints when a body dies. Test world
   teardown, ID reuse, multiple worlds and failed creation. Map
   `fixedRotation` to `motionLocks.angularZ`.

   Apply pending transforms before `b2World_Step`. Copy transient body,
   sensor and contact events before emitting any Qt signals. Synchronize
   targets, deliver fixture signals, then emit `stepped`. Validate both
   participants again after each callback. Queue destructive changes
   during dispatch and guard against recursive stepping. Never execute
   QML from a solver callback.

4. **Port fixtures, queries and drawing.** Keep `Fixture` as the QML
   owner of a shape or chain. Map every chain segment back to its fixture.
   Validate polygon hulls, preserve one-sided winding, supply both ghost
   vertices for open chains and keep `Edge` two-sided. Preserve the 16
   category flags when widening filters. Enable contact events explicitly
   and sensor events on both participants, including newly created shapes.

   Use origin and translation for `b2World_CastRay`. Preserve the
   `maxFraction` clipping contract and report unit normals with Y inverted.
   Start debug drawing with `b2DefaultDebugDraw()`, apply transforms and
   bounds, and replace obsolete profile counters. Check the conveyor,
   tube, filtering, raycast and endpoint rendering demos.

5. **Port joints in groups.** Convert anchors, axes and reference angles
   to local frames. Start with revolute, prismatic and weld joints. Then
   port wheel suspension using the X axis of frame A and verify angular
   speed and the ramp direction. For distance joints distinguish rigid
   length from a free range. A rope needs the spring enabled with zero
   hertz and limits enabled. Test switching modes at rest. Finish motor
   control and dragging using the [upstream mouse example](https://github.com/erincatto/box2d/blob/v3.2.0/samples/sample.cpp).
   Verify force limits and torque units before changing the boat demo.

6. **Release checks.** Update the launcher, resources, examples and
   migration notes together. Run the full suite and double-scale checks
   on Qt 6.5 and 6.12, then load every retained demo. Check Qbs, static
   and shared CMake builds, system-only builds without the submodule,
   installed imports, Windows and macOS. Run teardown and callback tests
   under ASan and UBSan. Document any remaining behavior changes before
   merging.
