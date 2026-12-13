# Chaos Vehicle Prototype

## Scope

`AROCVehiclePawn` is the C++ control foundation for the first drivable vehicle. It provides throttle, brake, steering, handbrake, a chase camera and a recovery/reset action through Enhanced Input. It does not provide a production car mesh, wheel definitions, vehicle animation, enter/exit interaction or tuned handling yet.

## Project dependency

The project enables Unreal's `ChaosVehiclesPlugin` and adds the `ChaosVehicles` module dependency. After pulling this branch, regenerate project files if Visual Studio asks, then open the project and restart the Editor if it prompts for plugin activation.

## Required Editor assets

Chaos Vehicles requires a correctly configured vehicle asset set. Create a Blueprint subclass of `AROCVehiclePawn` and configure:

1. A vehicle skeletal mesh with correctly named wheel bones.
2. A Physics Asset and suitable collision/physics setup.
3. Front/rear Wheel Blueprint classes derived from Chaos vehicle wheel classes.
4. Wheel Setup entries matching the skeletal mesh bone names.
5. A vehicle Animation Blueprint using the wheel controller.
6. An engine torque curve.
7. A Vehicle Input Mapping Context and five Input Actions:
   - Throttle: Axis1D, mapped to W / gamepad trigger.
   - Brake: Axis1D, mapped to S / gamepad trigger.
   - Steering: Axis1D, mapped to A/D and gamepad stick X.
   - Handbrake: Boolean, mapped to Space.
   - Reset Vehicle: Boolean, mapped to R.
8. Assign the context and actions to the vehicle Blueprint.

The official Unreal workflow is documented in the [Chaos Vehicles setup guide](https://dev.epicgames.com/documentation/unreal-engine/how-to-set-up-vehicles-in-unreal-engine).

## Controls and behavior

- Throttle and brake are clamped to 0..1.
- Steering is clamped to -1..1.
- Handbrake is released on action completion or cancellation.
- Reset raises the vehicle slightly, preserves yaw, levels pitch/roll, clears physics velocity and applies the handbrake.
- The chase camera follows vehicle yaw while avoiding direct pitch/roll inheritance.

## Acceptance tests

- Project loads with ChaosVehiclesPlugin enabled.
- Vehicle Blueprint has valid skeletal mesh, physics, wheel setup and torque curve assets.
- Throttle, brake and steering produce expected wheel/vehicle movement.
- Handbrake reliably releases when the action is canceled or released.
- Reset recovers an overturned vehicle without carrying its previous linear/angular velocity.
- No per-frame Tick is added by the C++ control layer.

## Verification status

Source-level implementation only. This PR has not been compiled with UE 5.9 and has not been tested in PIE. It cannot be considered a working drivable car until the required vehicle assets are configured and the local build and driving tests pass.
