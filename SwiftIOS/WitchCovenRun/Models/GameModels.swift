//  GameModels.swift
//  WitchCovenRun
//
//  Core data models for the game

import Foundation
import SpriteKit

// MARK: - Obstacle Types

enum ObstacleType: String, CaseIterable, Codable {
    case castleTower = "castle_tower"
    case scarecrow = "scarecrow"
    case jackOLantern = "jack_o_lantern"
    case blackCat = "black_cat"
    case flyingOwl = "flying_owl"
    case jumpingToad = "jumping_toad"
    
    var damage: Int {
        switch self {
        case .castleTower: return 2
        default: return 1
        }
    }
    
    var baseScore: Int {
        switch self {
        case .castleTower: return 50
        case .jackOLantern: return 30
        case .flyingOwl: return 40
        default: return 25
        }
    }
    
    var spawnWeight: Double {
        switch self {
        case .castleTower: return 0.15
        case .scarecrow: return 0.20
        case .jackOLantern: return 0.20
        case .blackCat: return 0.15
        case .flyingOwl: return 0.15
        case .jumpingToad: return 0.15
        }
    }
    
    var textureName: String {
        return "obstacle_\(rawValue)"
    }
}

// MARK: - Powerup Types

enum PowerupType: String, CaseIterable, Codable {
    case shield = "shield"
    case speedBoost = "speed_boost"
    case coinMagnet = "coin_magnet"
    case doubleCoins = "double_coins"
    case extraLife = "extra_life"
    
    var duration: TimeInterval {
        switch self {
        case .shield: return 8.0
        case .speedBoost: return 6.0
        case .coinMagnet: return 10.0
        case .doubleCoins: return 10.0
        case .extraLife: return 0 // Instant
        }
    }
    
    var textureName: String {
        return "powerup_\(rawValue)"
    }
    
    var color: SKColor {
        switch self {
        case .shield: return SKColor(red: 0.2, green: 0.8, blue: 1.0, alpha: 1.0)
        case .speedBoost: return SKColor(red: 1.0, green: 0.6, blue: 0.0, alpha: 1.0)
        case .coinMagnet: return SKColor(red: 1.0, green: 0.9, blue: 0.0, alpha: 1.0)
        case .doubleCoins: return SKColor(red: 1.0, green: 0.5, blue: 1.0, alpha: 1.0)
        case .extraLife: return SKColor(red: 0.0, green: 1.0, blue: 0.4, alpha: 1.0)
        }
    }
}

// MARK: - Customization Items

enum CustomizationCategory: String, CaseIterable, Codable {
    case broom = "broom"
    case coat = "coat"
    case hat = "hat"
}

struct CustomizationItem: Codable, Identifiable, Hashable {
    let id: Int
    let name: String
    let cost: Int
    let category: CustomizationCategory
    var isUnlocked: Bool
    var isEquipped: Bool
    
    // Gameplay bonuses
    let speedMultiplier: Double
    let dashCooldownMultiplier: Double
    let coinMultiplier: Double
    let scoreMultiplier: Double
    let healthMultiplier: Double
    
    var textureName: String {
        return "\(category.rawValue)_\(id)"
    }
}

// MARK: - Witch Character Model

struct WitchModel: Codable {
    var position: CGPoint = CGPoint(x: 100, y: 300)
    var velocity: CGVector = .zero
    var health: Int = 3
    var maxHealth: Int = 3
    var isInvincible: Bool = false
    var invincibilityTimer: TimeInterval = 0
    var isDashing: Bool = false
    var dashTimer: TimeInterval = 0
    var dashCooldownTimer: TimeInterval = 0
    var canDash: Bool = true
    var verticalInput: CGFloat = 0
    
    // Customization
    var equippedBroom: Int = 0
    var equippedCoat: Int = 0
    var equippedHat: Int = 0
    
    // Stats (modified by customization)
    var baseSpeed: CGFloat = 400
    var maxSpeed: CGFloat = 1000
    var dashSpeed: CGFloat = 1500
    var dashDuration: TimeInterval = 0.3
    var dashCooldown: TimeInterval = 1.5
    var gravity: CGFloat = 800
    var flyForce: CGFloat = 1200
    
    mutating func applyCustomization(items: [CustomizationItem]) {
        let broom = items.first { $0.category == .broom && $0.isEquipped }
        let coat = items.first { $0.category == .coat && $0.isEquipped }
        let hat = items.first { $0.category == .hat && $0.isEquipped }
        
        baseSpeed = 400 * broom?.speedMultiplier ?? 1.0 * coat?.speedMultiplier ?? 1.0 * hat?.speedMultiplier ?? 1.0
        maxSpeed = 1000 * broom?.speedMultiplier ?? 1.0 * coat?.speedMultiplier ?? 1.0 * hat?.speedMultiplier ?? 1.0
        dashCooldown = 1.5 * (broom?.dashCooldownMultiplier ?? 1.0) * (coat?.dashCooldownMultiplier ?? 1.0) * (hat?.dashCooldownMultiplier ?? 1.0)
        maxHealth = 3 * (coat?.healthMultiplier ?? 1.0) * (hat?.healthMultiplier ?? 1.0)
        health = min(health, Int(maxHealth))
    }
}

// MARK: - Game State

enum GameState: Equatable {
    case mainMenu
    case playing
    case paused
    case gameOver(finalScore: Int, coinsEarned: Int, isNewHighScore: Bool)
    case shop(category: CustomizationCategory)
}

struct GameStats: Codable {
    var highScore: Int = 0
    var totalCoins: Int = 0
    var totalDistance: Int = 0
    var runsCompleted: Int = 0
    var bestRunTime: TimeInterval = 0
    var totalObstaclesDodged: Int = 0
    var totalCoinsCollected: Int = 0
    var totalPowerupsCollected: Int = 0
    var obstacleHitCounts: [String: Int] = [:]
    
    // Settings
    var musicVolume: Float = 1.0
    var sfxVolume: Float = 1.0
    var hapticsEnabled: Bool = true
    var autoDashEnabled: Bool = false
    var hasCompletedTutorial: Bool = false
    
    // Customization
    var unlockedItems: [CustomizationItem] = []
    var equippedBroom: Int = 0
    var equippedCoat: Int = 0
    var equippedHat: Int = 0
}

// MARK: - Environment Themes

enum EnvironmentTheme: String, CaseIterable, Codable {
    case spookyForest = "spooky_forest"
    case hauntedCastle = "haunted_castle"
    case pumpkinPatch = "pumpkin_patch"
    case witchVillage = "witch_village"
    case graveyard = "graveyard"
    case covenGrounds = "coven_grounds"
    
    var backgroundColor: SKColor {
        switch self {
        case .spookyForest: return SKColor(red: 0.1, green: 0.15, blue: 0.1, alpha: 1.0)
        case .hauntedCastle: return SKColor(red: 0.15, green: 0.1, blue: 0.15, alpha: 1.0)
        case .pumpkinPatch: return SKColor(red: 0.3, green: 0.15, blue: 0.05, alpha: 1.0)
        case .witchVillage: return SKColor(red: 0.2, green: 0.1, blue: 0.2, alpha: 1.0)
        case .graveyard: return SKColor(red: 0.1, green: 0.1, blue: 0.1, alpha: 1.0)
        case .covenGrounds: return SKColor(red: 0.3, green: 0.1, blue: 0.3, alpha: 1.0)
        }
    }
    
    var obstacleWeights: [ObstacleType: Double] {
        switch self {
        case .spookyForest:
            return [.scarecrow: 0.3, .jumpingToad: 0.25, .flyingOwl: 0.2, .blackCat: 0.15, .castleTower: 0.05, .jackOLantern: 0.05]
        case .hauntedCastle:
            return [.castleTower: 0.4, .flyingOwl: 0.2, .blackCat: 0.15, .scarecrow: 0.1, .jackOLantern: 0.1, .jumpingToad: 0.05]
        case .pumpkinPatch:
            return [.jackOLantern: 0.5, .scarecrow: 0.2, .jumpingToad: 0.15, .blackCat: 0.1, .flyingOwl: 0.05]
        case .witchVillage:
            return [.castleTower: 0.2, .scarecrow: 0.2, .jackOLantern: 0.2, .blackCat: 0.15, .flyingOwl: 0.15, .jumpingToad: 0.1]
        case .graveyard:
            return [.blackCat: 0.3, .flyingOwl: 0.25, .castleTower: 0.15, .scarecrow: 0.1, .jackOLantern: 0.1, .jumpingToad: 0.1]
        case .covenGrounds:
            return [.castleTower: 0.2, .jackOLantern: 0.2, .flyingOwl: 0.2, .blackCat: 0.15, .scarecrow: 0.15, .jumpingToad: 0.1]
        }
    }
    
    var coinSpawnChance: Double {
        switch self {
        case .spookyForest: return 0.3
        case .hauntedCastle: return 0.25
        case .pumpkinPatch: return 0.4
        case .witchVillage: return 0.35
        case .graveyard: return 0.2
        case .covenGrounds: return 0.5
        }
    }
    
    var powerupSpawnChance: Double {
        switch self {
        case .spookyForest: return 0.05
        case .hauntedCastle: return 0.08
        case .pumpkinPatch: return 0.05
        case .witchVillage: return 0.1
        case .graveyard: return 0.07
        case .covenGrounds: return 0.15
        }
    }
}

// MARK: - Difficulty Settings

struct DifficultySettings {
    let baseObstacleSpeed: CGFloat = 400
    let maxObstacleSpeed: CGFloat = 1000
    let speedIncreasePerKm: CGFloat = 50
    let minSpawnGap: CGFloat = 300
    let maxSpawnGap: CGFloat = 800
    let spawnAheadDistance: CGFloat = 1500
    let despawnBehindDistance: CGFloat = 500
    let themeChangeDistance: CGFloat = 5000
}