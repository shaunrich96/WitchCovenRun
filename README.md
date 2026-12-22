# Witch Coven Run

An infinite runner game where a cute red-haired witch flies on her broom to the annual Coven Meet, dodging spooky obstacles.

## Game Features

### Protagonist
- **Cute red-haired female witch** with anime pixel art style
- **Green eyes**, **round glasses**, **mild freckles** on cheeks
- **Pink glossy lips**
- Flies on a broomstick

### Obstacles
1. **Castle Towers** - Tall stone towers (2 damage)
2. **Scarecrows** - Swaying in fields (1 damage)
3. **Jack-o'-Lanterns** - Giant pumpkins, some pulsing (1 damage)
4. **Sleeping Black Cats** - Wake up and jump when approached (1 damage)
5. **Flying Owls** - Various flight patterns including dive bombs (1 damage)
6. **Jumping Toads** - Periodically jump from ground (1 damage)

### Customization Shop
- **Brooms** (5 styles): Classic, Swift, Golden, Phantom, Starfall
- **Coats** (5 styles): Classic, Warm Cloak, Feather Cloak, Lucky Coat, Mystic Robe
- **Hats** (5 styles): Classic, Wide Brim, Pointy, Cat Ears, Crown of Stars

### Gameplay
- Infinite horizontal scrolling
- Touch controls for mobile
- Score based on distance + coins collected
- Coins used to purchase customizations
- Progressive difficulty increase
- Environment themes change every ~5km

## Technical Stack

- **Engine**: Unreal Engine 5.9
- **Language**: C++ with Blueprint support
- **2D Framework**: Paper2D
- **Input**: Enhanced Input System
- **UI**: UMG (Unreal Motion Graphics)
- **Save System**: USaveGame
- **Platforms**: Android, iOS, Windows, Mac

## Project Structure

```
WitchCovenRun/
├── WitchCovenRun.uproject          # Project file (UE 5.9)
├── Config/
│   ├── DefaultGame.ini             # Game settings
│   ├── DefaultInput.ini            # Input mappings
│   └── DefaultEngine.ini           # Engine settings
├── Source/
│   └── WitchCovenRun/
│       ├── WitchCovenRun.Build.cs  # Build configuration
│       ├── Public/                 # Header files
│       │   ├── Character/          # Witch character
│       │   ├── Components/         # Reusable components
│       │   ├── Obstacles/          # Obstacle classes
│       │   ├── Gameplay/           # Game mode, pickups, generator
│       │   ├── UI/                 # Widget classes
│       │   └── Systems/            # Save game
│       └── Private/                # Implementation files
├── Content/
│   ├── Blueprints/                 # Blueprint classes
│   ├── Sprites/                    # Pixel art assets
│   ├── UI/                         # Widget blueprints
│   ├── Maps/                       # Levels
│   ├── Audio/                      # Sound effects & music
│   ├── Fonts/                      # Fonts
│   └── DataTables/                 # Game data
├── build.sh                        # Build script (macOS/Linux)
├── build.bat                       # Build script (Windows)
└── README.md                       # This file
```

## Building the Project

### Prerequisites

1. **Unreal Engine 5.9** installed via Epic Games Launcher
2. **Visual Studio 2022** (Windows) or **Xcode** (macOS)
3. **Android Studio** with NDK r26+ (for Android builds)
4. **Apple Developer Account** (for iOS builds)

### Desktop Development

1. Open `WitchCovenRun.uproject` in Unreal Editor 5.9
2. The project will compile C++ modules automatically
3. Press **Play** to test in editor

### Building for Android

```bash
# macOS/Linux
./build.sh android

# Windows
build.bat android
```

**Requirements:**
- Android SDK API 24+ (Android 7.0)
- NDK r26 or later
- Gradle 8.0+
- Keystore for signing (configure in Project Settings > Android)

**Output:** `/Builds/Android/WitchCovenRun/Android/WitchCovenRun-arm64.apk`

### Building for iOS

```bash
# macOS only
./build.sh ios
```

**Requirements:**
- macOS with Xcode 15+
- Apple Developer Certificate
- Provisioning Profile
- Bundle ID configured in Project Settings > iOS

**Output:** `/Builds/iOS/WitchCovenRun/IOS/WitchCovenRun.ipa`

### Building for All Platforms

```bash
./build.sh all
# or
build.bat all
```

## Mobile Controls

### Touch Controls (Implemented via Enhanced Input)
- **Tap & Hold** (anywhere): Fly upward
- **Release**: Fly downward
- **Double Tap**: Dash (invincibility frames)
- **Two-finger Tap**: Pause

### Gamepad Support
- **Left Stick / D-Pad**: Vertical movement
- **A / Cross**: Fly
- **B / Circle**: Dash
- **Start / Options**: Pause

### Keyboard (Desktop Testing)
- **W / Up Arrow**: Fly up
- **S / Down Arrow**: Fly down
- **Space**: Fly
- **Left Shift**: Dash
- **Escape / P**: Pause

## Asset Pipeline

### Pixel Art Import Settings (Paper2D)
```
Filter Mode: Point (Nearest Neighbor)
Compression: None
Generate Mip Maps: Off
Pixels Per Unit: 100
Sprite Pivot: Bottom-Center
```

### Character Animations (Flipbook Layout)
| Animation | Frames | Layout | Loop |
|-----------|--------|--------|------|
| Idle | 8 | Vertical (1×8) | Yes |
| Fly | 8 | Horizontal (8×1) | Yes |
| Dash | 4 | Horizontal (4×1) | No |
| Hurt | 2 | Horizontal (2×1) | No |
| Dead | 1 | Single | No |

### Obstacle Animations
Each obstacle type has unique animations:
- Castle Tower: Static with damage states
- Scarecrow: Swaying animation
- Jack-o'-Lantern: Pulsing glow
- Black Cat: Sleep → Wake → Jump
- Flying Owl: Wing flap cycles
- Jumping Toad: Idle → Jump → Land

## Customization System

### Broom Effects
| Broom | Speed | Dash | Coins | Score |
|-------|-------|------|-------|-------|
| Classic | 1.0x | 1.0x | 1.0x | 1.0x |
| Swift | 1.15x | 0.9x CD | 1.0x | 1.0x |
| Golden | 1.0x | 1.0x | 1.25x | 1.1x |
| Phantom | 1.0x | 1.5x Dur | 1.0x | 1.0x |
| Starfall | 1.1x | 1.0x | 1.15x | 1.15x |

### Coat Effects
| Coat | Health | Dash CD | Coins |
|------|--------|---------|-------|
| Classic | 1.0x | 1.0x | 1.0x |
| Warm Cloak | 1.2x | 1.0x | 1.0x |
| Feather Cloak | 1.0x | 0.8x | 1.0x |
| Lucky Coat | 1.0x | 1.0x | 1.3x |
| Mystic Robe | 1.1x | 1.0x | 1.1x |

### Hat Effects
| Hat | Score | Dash Speed | Coins | Health |
|-----|-------|------------|-------|--------|
| Classic | 1.0x | 1.0x | 1.0x | 1.0x |
| Wide Brim | 1.2x | 1.0x | 1.0x | 1.0x |
| Pointy | 1.0x | 1.15x | 1.0x | 1.0x |
| Cat Ears | 1.0x | 1.0x | 1.2x | 1.0x |
| Crown of Stars | 1.15x | 1.0x | 1.0x | 1.15x |

## Environment Themes

1. **Spooky Forest** - Dark trees, fog, basic obstacles
2. **Haunted Castle** - Stone walls, towers, more castle towers
3. **Pumpkin Patch** - Orange fields, many jack-o'-lanterns
4. **Witch Village** - Cute houses, mixed obstacles
5. **Graveyard** - Tombstones, more cats and owls
6. **Coven Grounds** - Magical, all obstacles, best rewards

## Performance Optimization

### Mobile Targets
- **Target FPS**: 60 on modern devices, 30 on older
- **Memory Budget**: < 512MB
- **Draw Calls**: < 50
- **Triangle Count**: < 50k per frame

### Optimizations Implemented
- Object pooling for obstacles, coins, powerups
- Distance-based culling (despawn behind player)
- Texture atlasing for sprites
- Simplified collision shapes
- No dynamic lighting (unlit materials)
- Compressed audio (Ogg Vorbis)

## Save Data

Stored in `WitchCovenSave` slot:
- High score
- Total coins
- Unlocked customizations
- Currently equipped items
- Statistics (distance, runs, obstacles dodged)
- Settings (volume, vibration, auto-dash)

## Development Commands

### Generate Project Files
```bash
# macOS/Linux
/Users/Shared/EpicGames/UE_5.9/Engine/BatchFiles/GenerateProjectFiles.sh WitchCovenRun.uproject

# Windows
"C:\Program Files\Epic Games\UE_5.9\Engine\BatchFiles\GenerateProjectFiles.bat" WitchCovenRun.uproject
```

### Compile C++ (Live Coding)
```bash
# In Unreal Editor: Ctrl+Alt+F11 (Live Coding)
# Or build from IDE: Build > Build Solution
```

### Run Tests
```bash
# Editor automation tests
./build.sh test
```

## Troubleshooting

### Common Issues

**1. "Module not found" errors**
- Verify all modules listed in `WitchCovenRun.Build.cs`
- Regenerate project files
- Rebuild from IDE

**2. Paper2D sprites blurry**
- Check import settings: Filter Mode = Point, Mip Maps = Off
- Verify Pixels Per Unit = 100

**3. Touch input not working on mobile**
- Verify `DefaultTouchInterface` in Project Settings
- Check Enhanced Input mappings include Touch1, Touch2
- Ensure `bUseMouseForTouch=true` in DefaultInput.ini

**4. Android build fails**
- Verify NDK path in Project Settings > Android
- Check keystore configuration
- Ensure Gradle version compatibility

**5. iOS build fails**
- Verify provisioning profile matches Bundle ID
- Check Xcode command line tools installed
- Ensure signing certificate in Keychain

## License

MIT License - See LICENSE file for details.

## Credits

- Engine: Unreal Engine 5.9 by Epic Games
- Pixel Art Style: Inspired by classic anime aesthetics
- Built with Hermes Agent assistance

---

**Happy Coding! 🧙‍♀️🧹✨**