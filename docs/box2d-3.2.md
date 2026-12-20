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
- Build with `-DBOX2D_DOUBLE_PRECISION=ON` for large worlds. Check
  `World.doublePrecision` at runtime. Local offsets and velocities
  remain single precision.
- Set `World.workerCount` before creating bodies or recording. The
  default is one. Box2D creates its own scheduler for multiple workers.
- Tune sleeping, continuous collision and warm starting using
  `enableSleeping`, `enableContinuous` and `enableWarmStarting`.
  `maxLinearSpeed`, `hitEventThreshold`, `restitutionThreshold` and
  `contactSpeed` use metres per second. `contactRecycleDistance` uses
  metres. Other controls include `contactHertz`, `contactDampingRatio`,
  `restitutionIterations` and `enableRestitutionPropagation`.
- `World.profile` reports Box2D timings, `synchronize` and `emitSignals`
  in milliseconds. Use `getCounters()` for body, shape, joint, contact
  and task counts, and `getStateHash()` to compare simulation states.

## Bodies and fixtures

- Lock individual axes with `fixedX`, `fixedY` and `fixedRotation`.
  Bodies support `sleepThreshold`, `safetyFactor` for continuous
  collision and `enableContactRecycling`. Set `allowFastRotation`
  before creating the body.
- `setTargetTransform(position, angle, timeStep)` sets velocities to
  reach a target in the given time. Use `applyLinearImpulseToCenter()`,
  `clearForces()`, `wakeTouching()`, `setMassData(mass, center, inertia)`
  and `getBounds()` for direct body control.
- A `Capsule` joins two circles with local centres `point1` and `point2`
  and a common `radius`. A rounded `Box` keeps its outer dimensions.
  A `Polygon` adds its radius around the convex hull. Set `Chain.loose`
  to create individual one-sided segments. Sensor chains always use
  loose segments.
- Set `rollingResistance` on a fixture or call
  `applyWind(velocity, drag, lift)` each step. `contains(point)` and
  `closestPoint(point)` take world coordinates. `sensorOverlaps()`
  returns the fixtures currently overlapping a sensor.
- `DebugDraw` draws capsules and rounded corners. Additional flags include
  `ChainNormals`, `JointExtras`, `GraphColors`, `ContactNormals`,
  `ContactForces`, `FrictionForces`, `Islands` and `Queries` for replay.
  Box2D 3.2.0 cannot query torque on mover or pogo joints, so the
  plugin skips `JointExtras` for worlds with either joint and for
  replays.

## Contacts and ray casts

Box2D buffers events during simulation. After a step, the plugin updates
the target items, delivers events for live fixtures, then emits `stepped`.
Removing a fixture can invalidate pending events for it, including an
end event. Sensors also use `beginContact` and `endContact`.

The mutable `Contact` object and `World.preSolve` and `postSolve` signals
are gone. For conveyor belts, set `Fixture.tangentSpeed` in metres per
second. For impacts, handle `Fixture.hit`. The point is in pixels and the
normal points towards the other fixture. The speed is in metres per
second. Set `World.hitEventThreshold` to adjust the speed threshold.
Fixtures can opt into Box2D's `enableContactEvents`, `enableSensorEvents`
and `enableHitEvents` independently. All three default to true. For
contacts, either participant can request events for the pair.

`beginContact(other, contact)`, `endContact(other, contact)` and
`hit(other, point, normal, approachSpeed, contact)` pass a contact handle
as their last argument. Existing handlers can ignore it. Call
`contact.manifold()` to read the current solver data on demand.

```qml
onBeginContact: (other, contact) => {
    const manifold = contact.manifold()
    if (manifold) {
        for (const point of manifold.points)
            console.log(point.position, point.totalNormalImpulse)
    }
}
```

You can keep the handle and query it again after each step. Each call
returns a snapshot, or `null` for sensors, expired contacts and contacts
without points. An earlier handler may already have removed the contact.
By `endContact` the points are usually gone.

The manifold contains a unit `normal` towards the other fixture,
`rollingImpulse` and one or two `points`. Each point has a world
`position`, `separation` and offsets from the two centres of mass
(`anchor` and `otherAnchor`), all in pixels. As with hit events, the
position is reconstructed from an anchor and can lag a moving pair.
Use `id` and `persisted` to track points across steps. Box2D can report
speculative points, so check `totalNormalImpulse` for an interaction.
The other solver values are `normalImpulse`, `tangentImpulse` and the
pre-solve `normalVelocity` in metres per second. Enable hit events for
reliable velocity data.

`RayCast.fixtureReported` now supplies a unit normal. The hit point still
uses pixels. Inside the handler, set `maxFraction` to zero to stop or to
the reported fraction to clip subsequent hits. The order is unspecified.

## Spatial queries

Use `World.rayCastClosest(from, to)` for a single hit. The result has
`fixture`, `point`, `normal` and `fraction`, or is empty for a miss.
`overlapAABB(rect)` returns broad-phase candidates. For exact tests,
pass a point, segment or convex set of up to eight local points and a
radius. One point with a radius makes a circle, two make a capsule.

```qml
const circle = [Qt.point(0, 0)]
const nearby = world.overlapShape(center, circle, 32)
world.shapeCast(ray, start, end, circle, 8)
world.explode(center, 64, 2, 16)
```

`shapeCast` reports through a `RayCast` object. Set its `filter` or pass a
final filter object to the closest hit, overlap and explosion methods.
Use `{maskBits: Fixture.Category2}` to select a category. Queries also
accept `categoryBits`. For all 64 bits, use hexadecimal strings such as
`"0x8000000000000000"` in filters and on `Fixture.categoryBits` and
`Fixture.maskBits`. This avoids rounding in JavaScript. The existing
`categories` and `collidesWith` flags cover the first 16 categories.

`explode(position, radius, impulsePerLength, falloff)` applies a radial
impulse. Both radius and falloff use pixels. A negative impulse pulls
objects inward.

For kinematic movement, pass a standalone `Capsule` to
`castMover(capsule, position, delta)` to get the travel fraction, or
`moveCapsule(capsule, position, delta)` to slide along obstacles. The
latter returns `position`, `clippedDelta` and `fixtures`. Both accept an
optional filter. The caller applies the resulting position.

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
  `dampingRatio` on wheel joints. Wheel springs are enabled by default.
  Use `enableLimit`, `lowerTranslation` and `upperTranslation` to limit
  suspension travel. Weld joints expose `linearHertz`, `linearDampingRatio`,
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
  Spring and velocity controls can run together. This example drives a
  body to the right while keeping its orientation aligned with the
  anchor. Forces use newtons and torques use newton-metres.

  ```qml
  MotorJoint {
      bodyA: anchor
      bodyB: platform
      linearVelocity: Qt.point(2, 0)
      maxVelocityForce: 100
      angularHertz: 5
      angularDampingRatio: 1
      maxSpringTorque: 50
  }
  ```

  See the [mouse](../examples/mouse/main.qml),
  [friction](../examples/friction/main.qml) and
  [boat](../examples/motorjoint/boat.qml) examples.
- `DistanceJoint` supports `lowerSpringForce`, `upperSpringForce` and a
  motor. Enable the spring for limits and motor control, then set
  `enableMotor`, `motorSpeed` and `maxMotorForce`. Read `getCurrentLength()`,
  `getMotorForce()` and `getSpringForce()` after stepping.
- Prismatic and revolute springs use `enableSpring`, `hertz` and
  `dampingRatio`. Set `targetTranslation` in pixels or `targetAngle`
  in degrees. Use `getMotorForce()` on a slider and `getMotorTorque()`
  on a hinge or wheel.
- Distance and prismatic motor speeds use pixels per second. Revolute and wheel
  motor speeds use degrees per second. The existing `getJointSpeed()`
  methods return metres per second or radians per second.
- Revolute limits are relative to the reference angle and restricted to
  about ±178 degrees. For a wider offset range, centre it with
  `referenceAngle` as in the revolute plot example.
- Call `getReactionForce()` and `getReactionTorque()` without an inverse
  time step. Box2D now calculates the force and torque directly.
  `getLinearSeparation()` and `getAngularSeparation()` return pixels and
  degrees. These two methods and `getReactionTorque()` return zero for
  mover and pogo joints.
- Set `forceThreshold` or `torqueThreshold` and handle
  `onThresholdExceeded: bodyB = null` to break a joint. The signal is
  delivered after simulation. Other shared controls are `constraintHertz`,
  `constraintDampingRatio`, `drawScale` and `wakeBodies()`.
- A `FilterJoint` disables collisions between two bodies without
  constraining motion. A `MoverJoint` drives `linearVelocity` with
  independent X and Y force caps in `maxVelocityForce`.
- A `PogoJoint` supports a dynamic character along a ground `normal`.
  Set the anchors, `localAngleB`, `restLength`, `hertz`, `dampingRatio`,
  `maxTensionForce` and `maxCompressionForce`. If rebuilding the joint
  each step, carry `getImpulse()` and `getCurrentSpeed()` forward as
  `initialImpulse` and `initialVelocity`.
- Box2D 3.2 has no gear or pulley joint. The plugin no longer exports
  `GearJoint` or `PulleyJoint`. Applications using those constraints need
  to stay on the previous plugin until they have a replacement.

## Recording and snapshots

Box2D's experimental recording format captures the simulation. QML items
and JavaScript state stay in the application. Use a separate `Replay`
for inspection so live bodies keep their QML associations.

```qml
world.startRecording()
world.step()
world.step()
const replay = world.stopRecording()
debugDraw.replay = replay
replay.seekFrame(1)
```

Keep a reference to the replay while using it. `step()` advances one
frame and returns false at the end. Use `frame`, `frameCount`,
`queryCount`, `restart()` and `getStateHash()` for inspection. Clear
`DebugDraw.replay` to show the live world again.

`world.snapshot()` creates an independent simulation at the current
step. Its `step()` advances physics without further application input and
`restart()` restores the captured state. Seeking applies to recordings
only. Both types expose their original bytes as `data` for export.

The bundled build guards zero-length array clears in Box2D 3.2.0's
snapshot reader. An unpatched system library can trigger undefined
behaviour sanitizer diagnostics when restoring empty arrays.
