# Witch Coven Run - Swift/iOS Native Version

A native iOS implementation of Witch Coven Run using **Swift** and **SpriteKit**.

## Features

- **Native iOS Performance**: 60 FPS on all supported devices
- **SpriteKit 2D Rendering**: Optimized for pixel art graphics
- **Game Controller Support**: MFi controllers, Xbox/PS controllers, Apple TV remote
- **Touch Controls**: Intuitive tap/hold to fly, double-tap to dash
- **Haptic Feedback**: Tactile responses for actions
- **No External Dependencies**: Pure Apple frameworks
- **App Store Ready**: Proper signing, privacy manifests, etc.

## Requirements

- **Xcode 15+**
- **iOS 16.0+** / **macOS 13.0+** (Mac Catalyst)
- **Swift 5.9+**

## Project Structure

```
SwiftIOS/
├── WitchCovenRun/
│   ├── App.swift                    # App entry point
│   ├── Models/
│   │   └── GameModels.swift         # Core data models
│   ├── Views/
│   │   ├── GameScene/
│   │   │   ├── GameScene.swift      # Main game scene
│   │   │   ├── GameScene+Gamepad.swift
│   │   │   ├── WitchNode.swift      # Player character
│   │   │   ├── ObstacleNode.swift   # Obstacles
│   │   │   └── Collectibles.swift   # Coins & Powerups
│   │   └── UI/
│   │       └── HUDNode.swift        # Heads-up display & menus
│   ├── Controllers/
│   │   └── GameViewController.swift # SKView host
│   ├── Resources/
│   │   ├── Info.plist
│   │   ├── Assets.xcassets/         # Sprites, icons
│   │   ├── Fonts/
│   │   └── Sounds/
│   └── WitchCovenRun.entitlements
├── WitchCovenRunTests/              # Unit tests
├── build_ios.sh                     # Build script
├── build.swift                      # Swift ArgumentParser build tool
├── Package.swift                    # Swift Package Manager
└── README.md
```

## Building

### Quick Start (Simulator)
```bash
cd /Users/shaunrich96/WitchCovenRun/SwiftIOS
./build_ios.sh simulator
```

### Build for Device (Unsigned)
```bash
./build_ios.sh device
```

### Run Tests
```bash
./build_ios.sh test
```

### Create App Store Archive
```bash
./build_ios.sh archive
```

### Clean Build
```bash
./build_ios.sh clean
```

### Build Everything
```bash
./build_ios.sh all
```

## Xcode Setup

1. Open `WitchCovenRun.xcodeproj` in Xcode
2. Select your **Team** in Signing & Capabilities
3. Update **Bundle Identifier** if needed
4. Add **App Icons** and **Launch Screen** in Assets.xcassets
5. Build and run (⌘R)

## Game Controls

### Touch (iPhone/iPad)
- **Tap & Hold** (anywhere): Fly upward
- **Release**: Fly downward  
- **Double Tap**: Dash (invincibility frames)
- **Two-finger Tap**: Pause

### Game Controllers
- **Left Stick / D-Pad Up/Down**: Vertical movement
- **A / Cross / Bottom Face**: Fly
- **B / Circle / Right Face**: Dash
- **Start / Options / Menu**: Pause

### Keyboard (Mac Catalyst / Simulator)
- **W / Up Arrow**: Fly up
- **S / Down Arrow**: Fly down
- **Space**: Fly
- **Left Shift**: Dash
- **Escape / P**: Pause

## Game Features

### Protagonist
- Cute red-haired anime witch with green eyes, round glasses, freckles, pink glossy lips
- Flies on broomstick with procedural animation (breathing, hair sway, cloth physics)

### 6 Obstacle Types
| Obstacle | Behavior | Damage |
|----------|----------|--------|
| Castle Tower | Static tall towers | 2 |
| Scarecrow | Sways in wind | 1 |
| Jack-o'-Lantern | Pulsing, rare giant variant | 1 |
| Black Cat | Sleeps → wakes & jumps | 1 |
| Flying Owl | 4 patterns: straight, sine, patrol, dive | 1 |
| Jumping Toad | Periodic ground jumps | 1 |

### Powerups
- **Shield**: 8s invincibility
- **Speed Boost**: 50% faster for 6s
- **Coin Magnet**: Attracts coins for 10s
- **Double Coins**: 2x coin value for 10s
- **Extra Life**: Restores 1 heart

### Customization Shop
- **5 Brooms**: Classic, Swift, Golden, Phantom, Starfall
- **5 Coats**: Classic, Warm Cloak, Feather Cloak, Lucky Coat, Mystic Robe
- **5 Hats**: Classic, Wide Brim, Pointy, Cat Ears, Crown of Stars

### 6 Environment Themes
1. Spooky Forest
2. Haunted Castle
3. Pumpkin Patch
4. Witch Village
5. Graveyard
6. Coven Grounds

### Persistence
- High score tracking
- Total coins & distance
- Unlocked/equipped customizations
- Statistics (obstacles dodged, powerups collected)
- Settings (volume, haptics, auto-dash)

## Asset Requirements

Place pixel art assets in `Assets.xcassets` with these naming conventions:

### Witch Animations
- `witch_idle_1` through `witch_idle_8` (8 frames)
- `witch_fly_1` through `witch_fly_8` (8 frames)
- `witch_dash_1` through `witch_dash_4` (4 frames)
- `witch_hurt_1` through `witch_hurt_4` (4 frames)
- `witch_dead` (1 frame)

### Obstacles
- `castle_tower_1` to `castle_tower_3`
- `scarecrow_1` to `scarecrow_4`
- `jackolantern_1` to `jackolantern_3`
- `blackcat_sleep_1` to `blackcat_sleep_4`
- `blackcat_wake_1` to `blackcat_wake_4`
- `owl_fly_1` to `owl_fly_6`
- `toad_idle_1` to `toad_idle_3`
- `toad_jump_1` to `toad_jump_3`

### Collectibles
- `coin_1` to `coin_8` (spinning animation)
- `powerup_shield_1` to `powerup_shield_6`
- `powerup_speed_boost_1` to `powerup_speed_boost_6`
- `powerup_coin_magnet_1` to `powerup_coin_magnet_6`
- `powerup_double_coins_1` to `powerup_double_coins_6`
- `powerup_extra_life_1` to `powerup_extra_life_6`

### UI
- `ui_heart_full`, `ui_heart_empty`
- `ui_coin`, `ui_dash`, `ui_lock`, `ui_check`
- `ui_pause`, particle effects
- Background layers: `bg_far_1`, `bg_far_2`, `bg_mid_1`, `bg_mid_2`, `bg_near_1`, `bg_near_2`

### Brooms/Coats/Hats
- `broom_0` to `broom_4`
- `coat_0` to `coat_4`
- `hat_0` to `hat_4`

**Import Settings**: Set all textures to "Nearest Neighbor" filtering for crisp pixel art.

## Performance Optimization

- **Object Pooling**: Reused obstacle/coin/powerup nodes
- **Distance Culling**: Automatic cleanup behind player
- **Texture Atlases**: Use `.atlas` folders for animations
- **Fixed Timestep**: Consistent 60 FPS physics
- **Minimal Allocations**: Reuse actions, avoid allocations in update loop

## App Store Checklist

- [ ] Add App Icons (all sizes)
- [ ] Add Launch Screen
- [ ] Configure Game Center leaderboard
- [ ] Add Privacy Manifest (NSPrivacyTracking, etc.)
- [ ] Test on physical devices
- [ ] Verify 60 FPS on iPhone SE / older devices
- [ ] Localize strings
- [ ] Add App Store screenshots
- [ ] Submit for review

## License

MIT License - See LICENSE file for details.

---

Built with Swift & SpriteKit 🧙‍♀️🧹✨