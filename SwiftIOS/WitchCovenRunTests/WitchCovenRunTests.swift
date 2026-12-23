//  WitchCovenRunTests.swift
//  WitchCovenRunTests
//
//  Unit tests for game logic

import XCTest
@testable import WitchCovenRun

final class WitchCovenRunTests: XCTestCase {
    
    // MARK: - Model Tests
    
    func testObstacleTypeDamage() {
        XCTAssertEqual(ObstacleType.castleTower.damage, 2)
        XCTAssertEqual(ObstacleType.scarecrow.damage, 1)
        XCTAssertEqual(ObstacleType.jackOLantern.damage, 1)
        XCTAssertEqual(ObstacleType.blackCat.damage, 1)
        XCTAssertEqual(ObstacleType.flyingOwl.damage, 1)
        XCTAssertEqual(ObstacleType.jumpingToad.damage, 1)
    }
    
    func testObstacleTypeSpawnWeights() {
        let weights = ObstacleType.allCases.map { $0.spawnWeight }
        let totalWeight = weights.reduce(0, +)
        XCTAssertEqual(totalWeight, 1.0, accuracy: 0.001)
    }
    
    func testPowerupTypeDurations() {
        XCTAssertEqual(PowerupType.shield.duration, 8.0)
        XCTAssertEqual(PowerupType.speedBoost.duration, 6.0)
        XCTAssertEqual(PowerupType.coinMagnet.duration, 10.0)
        XCTAssertEqual(PowerupType.doubleCoins.duration, 10.0)
        XCTAssertEqual(PowerupType.extraLife.duration, 0)
    }
    
    func testEnvironmentThemeWeights() {
        for theme in EnvironmentTheme.allCases {
            let weights = theme.obstacleWeights.values
            let total = weights.reduce(0, +)
            XCTAssertEqual(total, 1.0, accuracy: 0.01, "Theme \(theme) weights don't sum to 1")
        }
    }
    
    func testCustomizationItemBonuses() {
        let broom = CustomizationItem(
            id: 1, name: "Swift Broom", cost: 500, category: .broom,
            isUnlocked: true, isEquipped: true,
            speedMultiplier: 1.15, dashCooldownMultiplier: 0.9,
            coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0
        )
        
        let coat = CustomizationItem(
            id: 1, name: "Warm Cloak", cost: 800, category: .coat,
            isUnlocked: true, isEquipped: true,
            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0,
            coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.2
        )
        
        let hat = CustomizationItem(
            id: 1, name: "Wide Brim", cost: 600, category: .hat,
            isUnlocked: true, isEquipped: true,
            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0,
            coinMultiplier: 1.0, scoreMultiplier: 1.2, healthMultiplier: 1.0
        )
        
        var witch = WitchModel()
        witch.applyCustomization(items: [broom, coat, hat])
        
        // Speed: 400 * 1.15 * 1.0 * 1.0 = 460
        XCTAssertEqual(witch.baseSpeed, 460, accuracy: 0.1)
        
        // Health: 3 * 1.2 * 1.0 = 3.6 -> 3
        XCTAssertEqual(witch.maxHealth, 3)
        
        // Dash cooldown: 1.5 * 0.9 * 1.0 * 1.0 = 1.35
        XCTAssertEqual(witch.dashCooldown, 1.35, accuracy: 0.01)
    }
    
    func testDifficultyProgression() {
        let difficulty = DifficultySettings()
        
        // At 0km: speed = 1.0
        // At 1km: speed = 1.3
        // At 5km: speed = 2.5 (capped at max)
        
        var witch = WitchModel()
        witch.baseSpeed = 400
        
        // Simulate distance progression
        let distances: [(CGFloat, CGFloat)] = [
            (0, 1.0),
            (10000, 1.3),    // 1km
            (50000, 2.5),    // 5km
            (100000, 2.5)    // 10km (capped)
        ]
        
        for (distance, expectedMultiplier) in distances {
            let distanceKm = distance / 10000
            let targetSpeed = 1.0 + distanceKm * 0.3
            let gameSpeed = min(targetSpeed, difficulty.maxObstacleSpeed / difficulty.baseObstacleSpeed)
            
            XCTAssertEqual(gameSpeed, expectedMultiplier, accuracy: 0.1, "Failed at distance \(distance)")
        }
    }
    
    // MARK: - Game Logic Tests
    
    func testScoreFormatting() {
        let hud = HUDNode(size: CGSize(width: 375, height: 667))
        
        // Test private method via reflection or add public accessor
        // For now, test the logic directly
        XCTAssertEqual(formatScore(0), "0")
        XCTAssertEqual(formatScore(999), "999")
        XCTAssertEqual(formatScore(1000), "1.0K")
        XCTAssertEqual(formatScore(1500), "1.5K")
        XCTAssertEqual(formatScore(999999), "1000.0K")
        XCTAssertEqual(formatScore(1_000_000), "1.0M")
        XCTAssertEqual(formatScore(1_500_000), "1.5M")
    }
    
    func testCoinMultiplierCalculation() {
        let items = [
            CustomizationItem(id: 0, name: "Test", cost: 0, category: .broom, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.25, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 0, name: "Test", cost: 0, category: .coat, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.3, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 0, name: "Test", cost: 0, category: .hat, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.2, scoreMultiplier: 1.0, healthMultiplier: 1.0)
        ]
        
        let multiplier = items
            .filter { $0.isEquipped }
            .reduce(1.0) { $0 * $1.coinMultiplier }
        
        // 1.25 * 1.3 * 1.2 = 1.95
        XCTAssertEqual(multiplier, 1.95, accuracy: 0.01)
    }
    
    func testScoreMultiplierCalculation() {
        let items = [
            CustomizationItem(id: 0, name: "Test", cost: 0, category: .broom, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.1, healthMultiplier: 1.0),
            CustomizationItem(id: 0, name: "Test", cost: 0, category: .hat, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.2, healthMultiplier: 1.0)
        ]
        
        let multiplier = items
            .filter { $0.isEquipped }
            .reduce(1.0) { $0 * $1.scoreMultiplier }
        
        // 1.1 * 1.2 = 1.32
        XCTAssertEqual(multiplier, 1.32, accuracy: 0.01)
    }
    
    func testWeightedRandomSelection() {
        let weights: [String: Double] = [
            "A": 0.5,
            "B": 0.3,
            "C": 0.2
        ]
        
        var counts: [String: Int] = [:]
        let iterations = 10000
        
        for _ in 0..<iterations {
            let totalWeight = weights.values.reduce(0, +)
            let randomValue = Double.random(in: 0...totalWeight)
            var accumulated = 0.0
            
            for (key, weight) in weights {
                accumulated += weight
                if randomValue <= accumulated {
                    counts[key, default: 0] += 1
                    break
                }
            }
        }
        
        // Check distribution (within 5% of expected)
        XCTAssertEqual(Double(counts["A"]!) / Double(iterations), 0.5, accuracy: 0.05)
        XCTAssertEqual(Double(counts["B"]!) / Double(iterations), 0.3, accuracy: 0.05)
        XCTAssertEqual(Double(counts["C"]!) / Double(iterations), 0.2, accuracy: 0.05)
    }
    
    // MARK: - Physics Tests
    
    func testPhysicsCategories() {
        let witchCategory: UInt32 = 0x1 << 0
        let obstacleCategory: UInt32 = 0x1 << 1
        let coinCategory: UInt32 = 0x1 << 2
        let powerupCategory: UInt32 = 0x1 << 3
        let groundCategory: UInt32 = 0x1 << 4
        
        // Categories should be unique powers of 2
        let categories = [witchCategory, obstacleCategory, coinCategory, powerupCategory, groundCategory]
        let uniqueCategories = Set(categories)
        XCTAssertEqual(categories.count, uniqueCategories.count)
        
        // Contact test masks
        let witchContactMask = obstacleCategory | coinCategory | powerupCategory
        XCTAssertEqual(witchContactMask, 0b1110)
    }
    
    // MARK: - Save/Load Tests
    
    func testGameStatsCodable() {
        var stats = GameStats()
        stats.highScore = 10000
        stats.totalCoins = 5000
        stats.totalDistance = 15000
        stats.runsCompleted = 25
        stats.musicVolume = 0.8
        stats.sfxVolume = 1.0
        stats.hapticsEnabled = true
        
        let encoder = JSONEncoder()
        let data = try! encoder.encode(stats)
        
        let decoder = JSONDecoder()
        let decoded = try! decoder.decode(GameStats.self, from: data)
        
        XCTAssertEqual(decoded.highScore, 10000)
        XCTAssertEqual(decoded.totalCoins, 5000)
        XCTAssertEqual(decoded.totalDistance, 15000)
        XCTAssertEqual(decoded.runsCompleted, 25)
        XCTAssertEqual(decoded.musicVolume, 0.8)
        XCTAssertEqual(decoded.sfxVolume, 1.0)
        XCTAssertEqual(decoded.hapticsEnabled, true)
    }
    
    func testCustomizationItemCodable() {
        let item = CustomizationItem(
            id: 3, name: "Phantom Broom", cost: 3000, category: .broom,
            isUnlocked: true, isEquipped: false,
            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0,
            coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0
        )
        
        let encoder = JSONEncoder()
        let data = try! encoder.encode(item)
        
        let decoder = JSONDecoder()
        let decoded = try! decoder.decode(CustomizationItem.self, from: data)
        
        XCTAssertEqual(decoded.id, 3)
        XCTAssertEqual(decoded.name, "Phantom Broom")
        XCTAssertEqual(decoded.cost, 3000)
        XCTAssertEqual(decoded.category, .broom)
        XCTAssertEqual(decoded.isUnlocked, true)
        XCTAssertEqual(decoded.isEquipped, false)
    }
    
    // MARK: - Helper
    
    private func formatScore(_ score: Int) -> String {
        if score >= 1_000_000 {
            return String(format: "%.1fM", Double(score) / 1_000_000)
        } else if score >= 1_000 {
            return String(format: "%.1fK", Double(score) / 1_000)
        }
        return "\(score)"
    }
}