# Generated C code

Generated from the B0 implementations with Atelier B `b2c`, profile `C9X`.

## Components

- `ElevatorContext_i` — concrete context constants
- `CabinState_i`
- `CabinCapacity_i`
- `CabinDoor_i`
- `ElevatorMaintenance_i`
- `ElevatorPanels_i`
- `ElevatorRequests_i`
- `ElevatorTimers_i`
- `RequestService_i`
- `ElevatorControl_i`

## Build

```sh
make
./smoke_test
```

The smoke test initialises the controller, registers an internal request for
floor 2, closes the door, dispatches the request, moves one floor, stops,
serves the request, and refreshes the panel display.

## Notes

- Translation profile: `C9X`
- Code generator: Atelier B `b2c`
- No Basic Machines are used by this project.
- The generated files are unmodified except for the CMake project name
  (`rsimp` → `elevador`). The provided `Makefile` is handwritten for
  environments without CMake.
