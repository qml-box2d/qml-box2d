# Migrating to Box2D 3.2

The plugin uses the [Box2D 3.2.0 C API](https://github.com/erincatto/box2d/tree/v3.2.0/include/box2d).
Change QML imports to `import Box2D 3.0` and rebuild the plugin and
application together. Use a separate import path for applications that
still need the 2.0 module.

## Stepping and coordinates

- Replace `velocityIterations` and `positionIterations` with
  `World.subStepCount`. The default is four substeps per 1/60 second.
  One call to `step()` still advances one `timeStep` and emits `stepped`
  once. Recursive steps from handlers are ignored.
- Apply sustained forces once per step. Box2D clears forces after each
  step. The world no longer exposes `autoClearForces` or `clearForces()`.
- Positions, lengths and local anchors use pixels. Positive Y points down.
  Linear velocities use metres per second. Body rotations and angular
  velocities use degrees and degrees per second, respectively.
- `World.profile` exposes `step`, `collide`, `solve`, `pairs`, `sensors`,
  `synchronize` and `emitSignals` in milliseconds.

## Contacts and ray casts

Box2D buffers events during simulation. After a step, the plugin updates
the target items, delivers events for live fixtures, then emits `stepped`.
Removing a fixture can invalidate pending events for it, including an
end event. Sensors also use `beginContact` and `endContact`.

The mutable `Contact` object and `World.preSolve` and `postSolve` signals
are gone. For conveyor belts, set `Fixture.tangentSpeed` in metres per
second. For impacts, handle `Fixture.hit(other, point, normal, approachSpeed)`.
The normal points towards the other fixture. The speed is in metres per
second. Hit events only cover impacts above Box2D's threshold.

`RayCast.fixtureReported` now supplies a unit normal. The hit point still
uses pixels. Inside the handler, set `maxFraction` to zero to stop or to
the reported fraction to clip subsequent hits. The order is unspecified.

## Joints

- A `DistanceJoint` is rigid by default. It takes its initial length from
  the anchors unless you set `length`. For a spring, set `enableSpring`,
  `hertz` and `dampingRatio`. Changes to limits can take several frames
  to settle.
- For a rope, allow free motion between the limits by using zero hertz.
  For example, the following limits the separation to 80 pixels.

  ```qml
  DistanceJoint {
      bodyA: anchor
      bodyB: load
      enableSpring: true
      hertz: 0
      enableLimit: true
      maxLength: 80
  }
  ```

- Replace `setLinearStiffness(frequency, ratio)` with `hertz` and
  `dampingRatio` on wheel and mouse joints. Wheel springs are enabled by
  default. Weld joints expose `linearHertz`, `linearDampingRatio`,
  `angularHertz` and `angularDampingRatio`. Zero hertz makes a weld rigid
  on the corresponding axis.
- Replace `MouseJoint` and `FrictionJoint` with `MotorJoint`. All motor
  settings default to zero. A motor only acts when its corresponding
  force or torque cap is positive.
- For dragging, set `localAnchorB` to the grab point in body B's local
  coordinates. Move `localAnchorA` on a static body with the pointer.
  Set `linearHertz`, `linearDampingRatio` and `maxSpringForce`. For
  rotation use `localAngleA` and `localAngleB` in degrees together with
  `angularHertz`, `angularDampingRatio` and `maxSpringTorque`.
- For friction, set `maxVelocityForce` and `maxVelocityTorque` and keep
  both target velocities at zero. Set `linearVelocity` in metres per
  second or `angularVelocity` in degrees per second to drive the bodies.
  Spring and velocity controls can run together.
- Prismatic motor speed is in pixels per second. Revolute and wheel
  motor speeds use degrees per second. The existing `getJointSpeed()`
  methods return metres per second or radians per second.
- Revolute limits are relative to the reference angle and restricted to
  about ±178 degrees. For a wider offset range, centre it with
  `referenceAngle` as in the revolute plot example.
- Call `getReactionForce()` and `getReactionTorque()` without an inverse
  time step. Box2D now calculates the force and torque directly.
- Box2D 3.2 has no gear or pulley joint. The plugin no longer exports
  `GearJoint` or `PulleyJoint`. Applications using those constraints need
  to stay on the previous plugin until they have a replacement.
