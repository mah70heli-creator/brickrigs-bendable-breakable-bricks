# Brick Rigs — Bendable & Breakable Bricks Mod

Adds realistic bendable and breakable bricks, fluid physics, and an in-game spawn menu bound to **F6**.

## What this project contains

- C++ module `BrickRigsBendableBreakable` with:
  - `ABendableBrick` — bricks that deform/bend under load (Chaos soft-body style)
  - `ABreakableBrick` — bricks that fracture and shatter on impact
  - `UFluidPhysicsComponent` — fluid/water simulation attached to bricks
  - `USpawnMenuWidget` — spawn menu UI toggled by **F6**
- Input config binding **F6** to toggle the spawn menu
- Mod descriptor (`ModInfo.json`)
- Packaging script to produce the `.pak`

## Requirements to build

1. Unreal Engine 5.x (matching the Brick Rigs version you target)
2. Brick Rigs modding kit / SDK (from the game's modding docs or community)
3. Brick Rigs game installed (for testing)

## Build steps

1. Copy this folder into your UE project's `Plugins/` (or Mods) directory.
2. Open the Brick Rigs UE project.
3. Enable the plugin in **Edit → Plugins**.
4. Compile (Build → Build Solution / `RunUAT BuildPlugin`).
5. Cook & package: run `Scripts/package_mod.bat` (Windows) or `Scripts/package_mod.sh` (Linux).
6. The resulting `.pak` goes into the Brick Rigs mods folder:
   - Windows: `%LOCALAPPDATA%/BrickRigs/Saved/Mods/` or `<Game>/BrickRigs/Content/Paks/Mods/`
7. Launch Brick Rigs, press **F6** in-game to open the spawn menu.

## Notes / limitations

- This is a source scaffold. The C++ references Brick Rigs brick base classes; adjust include paths / class names to match your SDK version.
- Fluid physics uses UE's Chaos/Niagara water; tune `FluidDensity`, `FluidViscosity` in the component.
- Bend/break thresholds are exposed as UProperties for in-editor tuning.
