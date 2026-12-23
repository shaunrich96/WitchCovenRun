//  GameScene.swift
//  WitchCovenRun
//
//  Main game scene using SpriteKit

import SpriteKit
import GameplayKit
import UIKit

class GameScene: SKScene, SKPhysicsContactDelegate {
    
    // MARK: - Properties
    
    private var witch: WitchNode!
    private var cameraNode: SKCameraNode!
    private var worldNode: SKNode!
    private var backgroundNode: SKNode!
    private var parallaxLayers: [ParallaxLayer] = []
    
    // Game state
    private var gameState: GameState = .mainMenu
    private var score: Int = 0
    private var coins: Int = 0
    private var distanceTraveled: CGFloat = 0
    private var gameSpeed: CGFloat = 1.0
    private var currentTheme: EnvironmentTheme = .spookyForest
    private var nextThemeChangeDistance: CGFloat = 5000
    
    // Spawning
    private var lastSpawnX: CGFloat = 0
    private var activeObstacles: [ObstacleNode] = []
    private var activeCoins: [CoinNode] = []
    private var activePowerups: [PowerupNode] = []
    private var spawnTimer: TimeInterval = 0
    
    // Physics categories
    private let witchCategory: UInt32 = 0x1 << 0
    private let obstacleCategory: UInt32 = 0x1 << 1
    private let coinCategory: UInt32 = 0x1 << 2
    private let powerupCategory: UInt32 = 0x1 << 3
    private let groundCategory: UInt32 = 0x1 << 4
    
    // UI
    private var hudNode: HUDNode!
    private var pauseButton: SKSpriteNode!
    
    // Settings
    private let difficulty = DifficultySettings()
    private var stats: GameStats!
    private var customizationItems: [CustomizationItem] = []
    
    // Touch handling
    private var isTouching: Bool = false
    private var touchLocation: CGPoint = .zero
    
    // MARK: - Scene Lifecycle
    
    override func didMove(to view: SKView) {
        setupPhysics()
        setupWorld()
        setupCamera()
        setupWitch()
        setupBackground()
        setupHUD()
        setupPauseButton()
        loadGameData()
        showMainMenu()
    }
    
    // MARK: - Setup
    
    private func setupPhysics() {
        physicsWorld.gravity = .zero
        physicsWorld.contactDelegate = self
        physicsWorld.speed = 1.0
    }
    
    private func setupWorld() {
        worldNode = SKNode()
        worldNode.name = "world"
        addChild(worldNode)
        
        backgroundNode = SKNode()
        backgroundNode.name = "background"
        worldNode.addChild(backgroundNode)
    }
    
    private func setupCamera() {
        cameraNode = SKCameraNode()
        camera = cameraNode
        worldNode.addChild(cameraNode)
        
        // Position camera to follow witch with offset
        cameraNode.position = CGPoint(x: 200, y: size.height / 2)
    }
    
    private func setupWitch() {
        witch = WitchNode()
        witch.position = CGPoint(x: 100, y: size.height / 2)
        witch.zPosition = 10
        worldNode.addChild(witch)
        
        // Apply customization
        witch.applyCustomization(items: customizationItems)
    }
    
    private func setupBackground() {
        // Create parallax layers for each theme
        let layerConfigs = [
            ParallaxLayerConfig(name: "far", speed: 0.1, textureNames: ["bg_far_1", "bg_far_2"]),
            ParallaxLayerConfig(name: "mid", speed: 0.3, textureNames: ["bg_mid_1", "bg_mid_2"]),
            ParallaxLayerConfig(name: "near", speed: 0.6, textureNames: ["bg_near_1", "bg_near_2"])
        ]
        
        for config in layerConfigs {
            let layer = ParallaxLayer(config: config, sceneSize: size)
            layer.zPosition = -10 + parallaxLayers.count * 2
            backgroundNode.addChild(layer)
            parallaxLayers.append(layer)
        }
    }
    
    private func setupHUD() {
        hudNode = HUDNode(size: size)
        hudNode.position = .zero
        hudNode.zPosition = 100
        cameraNode.addChild(hudNode)
    }
    
    private func setupPauseButton() {
        pauseButton = SKSpriteNode(imageNamed: "ui_pause")
        pauseButton.name = "pauseButton"
        pauseButton.size = CGSize(width: 50, height: 50)
        pauseButton.position = CGPoint(x: size.width - 60, y: size.height - 60)
        pauseButton.zPosition = 101
        pauseButton.alpha = 0.8
        cameraNode.addChild(pauseButton)
    }
    
    // MARK: - Game State Management
    
    func showMainMenu() {
        gameState = .mainMenu
        witch.setState(.idle)
        hudNode.showMainMenu()
        
        // Start ambient movement
        startAmbientAnimation()
    }
    
    func startGame() {
        gameState = .playing
        score = 0
        coins = 0
        distanceTraveled = 0
        gameSpeed = 1.0
        currentTheme = .spookyForest
        nextThemeChangeDistance = difficulty.themeChangeDistance
        lastSpawnX = witch.position.x
        
        // Clear existing objects
        clearAllObjects()
        
        // Reset witch
        witch.reset()
        witch.setState(.flying)
        witch.applyCustomization(items: customizationItems)
        
        // Spawn initial segment
        spawnInitialSegment()
        
        hudNode.startGame()
        hideMainMenu()
    }
    
    func pauseGame() {
        guard gameState == .playing else { return }
        gameState = .paused
        physicsWorld.speed = 0
        witch.pauseAnimations()
        hudNode.showPauseMenu()
        
        if stats.hapticsEnabled {
            let generator = UIImpactFeedbackGenerator(style: .medium)
            generator.impactOccurred()
        }
    }
    
    func resumeGame() {
        guard gameState == .paused else { return }
        gameState = .playing
        physicsWorld.speed = 1.0
        witch.resumeAnimations()
        hudNode.hidePauseMenu()
    }
    
    func gameOver() {
        gameState = .gameOver(finalScore: score, coinsEarned: coins, isNewHighScore: score > stats.highScore)
        
        // Update stats
        stats.runsCompleted += 1
        stats.totalDistance += Int(distanceTraveled / 100)
        stats.totalCoins += coins
        stats.totalCoinsCollected += coins
        
        let isNewHighScore = score > stats.highScore
        if isNewHighScore {
            stats.highScore = score
        }
        
        saveGameData()
        
        witch.setState(.dead)
        physicsWorld.speed = 0
        
        // Show game over after delay
        run(SKAction.sequence([
            SKAction.wait(forDuration: 1.0),
            SKAction.run { [weak self] in
                self?.hudNode.showGameOver(finalScore: self?.score ?? 0, coinsEarned: self?.coins ?? 0, isNewHighScore: isNewHighScore)
            }
        ]))
    }
    
    func restartGame() {
        // Reset everything
        activeObstacles.removeAll()
        activeCoins.removeAll()
        activePowerups.removeAll()
        
        for node in worldNode.children {
            if node.name != "background" && node !== witch && node !== cameraNode {
                node.removeFromParent()
            }
        }
        
        startGame()
    }
    
    // MARK: - Game Loop
    
    override func update(_ currentTime: TimeInterval) {
        guard gameState == .playing else { return }
        
        let deltaTime = 1.0 / 60.0 // Fixed timestep for consistency
        
        updateWitch(deltaTime)
        updateWorld(deltaTime)
        updateSpawning(deltaTime)
        updateParallax(deltaTime)
        updateCamera(deltaTime)
        updateDifficulty()
        checkThemeChange()
        cleanupBehindPlayer()
    }
    
    private func updateWitch(_ deltaTime: TimeInterval) {
        witch.update(deltaTime, verticalInput: isTouching ? 1.0 : -0.5)
        
        // Update dash cooldown
        if !witch.canDash {
            witch.dashCooldownTimer -= deltaTime
            if witch.dashCooldownTimer <= 0 {
                witch.canDash = true
            }
        }
        
        // Update invincibility
        if witch.isInvincible {
            witch.invincibilityTimer -= deltaTime
            if witch.invincibilityTimer <= 0 {
                witch.isInvincible = false
                witch.alpha = 1.0
            }
        }
    }
    
    private func updateWorld(_ deltaTime: TimeInterval) {
        let currentSpeed = witch.baseSpeed * gameSpeed
        distanceTraveled += currentSpeed * CGFloat(deltaTime)
        
        // Move world backwards (witch stays at fixed X, world moves)
        let moveDistance = currentSpeed * CGFloat(deltaTime)
        worldNode.position.x -= moveDistance
        
        // Update score based on distance
        let scoreGain = Int(currentSpeed * CGFloat(deltaTime) * 0.05)
        if scoreGain > 0 {
            addScore(scoreGain)
        }
        
        hudNode.updateDistance(Int(distanceTraveled / 100))
        hudNode.updateSpeed(Int(currentSpeed / 10))
    }
    
    private func updateSpawning(_ deltaTime: TimeInterval) {
        let playerX = -worldNode.position.x + witch.position.x
        
        // Spawn ahead
        while playerX + difficulty.spawnAheadDistance > lastSpawnX {
            spawnSegment()
        }
    }
    
    private func updateParallax(_ deltaTime: TimeInterval) {
        let cameraX = -worldNode.position.x
        for layer in parallaxLayers {
            layer.update(cameraX: cameraX)
        }
    }
    
    private func updateCamera(_ deltaTime: TimeInterval) {
        // Camera follows witch with smooth interpolation
        let targetX = witch.position.x + 200
        let targetY = witch.position.y
        
        cameraNode.position.x += (targetX - cameraNode.position.x) * 0.1
        cameraNode.position.y += (targetY - cameraNode.position.y) * 0.15
        
        // Clamp camera Y
        cameraNode.position.y = max(min(cameraNode.position.y, size.height - 100), 100)
    }
    
    private func updateDifficulty() {
        let distanceKm = distanceTraveled / 10000 // 100 units = 1 meter, 10000 = 1km
        let targetSpeed = 1.0 + distanceKm * 0.3
        gameSpeed = min(targetSpeed, difficulty.maxObstacleSpeed / difficulty.baseObstacleSpeed)
    }
    
    private func checkThemeChange() {
        if distanceTraveled >= nextThemeChangeDistance {
            changeTheme()
        }
    }
    
    private func changeTheme() {
        let oldTheme = currentTheme
        var newTheme: EnvironmentTheme
        
        repeat {
            newTheme = EnvironmentTheme.allCases.randomElement()!
        } while newTheme == oldTheme && EnvironmentTheme.allCases.count > 1
        
        currentTheme = newTheme
        nextThemeChangeDistance += difficulty.themeChangeDistance + CGFloat.random(in: -1000...1000)
        
        // Update parallax backgrounds
        updateParallaxForTheme(newTheme)
        
        // Visual feedback
        let flash = SKAction.sequence([
            SKAction.colorize(with: newTheme.backgroundColor, colorBlendFactor: 0.3, duration: 0.5),
            SKAction.colorize(withColorBlendFactor: 0, duration: 0.5)
        ])
        backgroundNode.run(flash)
    }
    
    private func updateParallaxForTheme(_ theme: EnvironmentTheme) {
        // In a real implementation, swap textures based on theme
        for (index, layer) in parallaxLayers.enumerated() {
            layer.tintColor = theme.backgroundColor.withAlphaComponent(0.3 + CGFloat(index) * 0.1)
        }
    }
    
    private func cleanupBehindPlayer() {
        let cameraX = -worldNode.position.x
        let cleanupX = cameraX - difficulty.despawnBehindDistance
        
        // Cleanup obstacles
        activeObstacles.removeAll { obstacle in
            if obstacle.position.x < cleanupX {
                obstacle.removeFromParent()
                return true
            }
            return false
        }
        
        // Cleanup coins
        activeCoins.removeAll { coin in
            if coin.position.x < cleanupX {
                coin.removeFromParent()
                return true
            }
            return false
        }
        
        // Cleanup powerups
        activePowerups.removeAll { powerup in
            if powerup.position.x < cleanupX {
                powerup.removeFromParent()
                return true
            }
            return false
        }
    }
    
    // MARK: - Spawning
    
    private func spawnInitialSegment() {
        for _ in 0..<5 {
            spawnSegment()
        }
    }
    
    private func spawnSegment() {
        let segmentLength = CGFloat.random(in: 400...800)
        let segmentStartX = lastSpawnX
        
        // Spawn obstacle group
        spawnObstacleGroup(at: segmentStartX + 200)
        
        // Spawn coins
        spawnCoins(in: segmentStartX..<(segmentStartX + segmentLength))
        
        // Spawn powerup (rare)
        if Double.random(in: 0...1) < currentTheme.powerupSpawnChance {
            spawnPowerup(at: segmentStartX + CGFloat.random(in: 200...segmentLength - 200))
        }
        
        lastSpawnX += segmentLength
    }
    
    private func spawnObstacleGroup(at startX: CGFloat) {
        let themeWeights = currentTheme.obstacleWeights
        let obstacleType = weightedRandom(from: themeWeights)
        
        let groupSize = Int.random(in: 1...3)
        let gap = CGFloat.random(in: difficulty.minSpawnGap...difficulty.maxSpawnGap)
        
        for i in 0..<groupSize {
            let x = startX + CGFloat(i) * gap + CGFloat.random(in: -50...50)
            let y = CGFloat.random(in: 100...(size.height - 100))
            
            let obstacle = ObstacleNode(type: obstacleType)
            obstacle.position = CGPoint(x: x, y: y)
            obstacle.zPosition = 5
            worldNode.addChild(obstacle)
            activeObstacles.append(obstacle)
            
            // Configure physics
            obstacle.setupPhysics(obstacleCategory: obstacleCategory, witchCategory: witchCategory)
        }
    }
    
    private func spawnCoins(in range: Range<CGFloat>) {
        let coinCount = Int.random(in: 3...8)
        let spacing = (range.upperBound - range.lowerBound) / CGFloat(coinCount + 1)
        
        for i in 0..<coinCount {
            if Double.random(in: 0...1) > currentTheme.coinSpawnChance { continue }
            
            let x = range.lowerBound + CGFloat(i + 1) * spacing + CGFloat.random(in: -30...30)
            let y = CGFloat.random(in: 150...(size.height - 150))
            
            let coin = CoinNode()
            coin.position = CGPoint(x: x, y: y)
            coin.zPosition = 3
            worldNode.addChild(coin)
            activeCoins.append(coin)
            
            coin.setupPhysics(coinCategory: coinCategory, witchCategory: witchCategory)
        }
    }
    
    private func spawnPowerup(at x: CGFloat) {
        let powerupType = PowerupType.allCases.randomElement()!
        let y = CGFloat.random(in: 150...(size.height - 150))
        
        let powerup = PowerupNode(type: powerupType)
        powerup.position = CGPoint(x: x, y: y)
        powerup.zPosition = 4
        worldNode.addChild(powerup)
        activePowerups.append(powerup)
        
        powerup.setupPhysics(powerupCategory: powerupCategory, witchCategory: witchCategory)
    }
    
    private func weightedRandom<T>(from dict: [T: Double]) -> T {
        let totalWeight = dict.values.reduce(0, +)
        let randomValue = Double.random(in: 0...totalWeight)
        var accumulated = 0.0
        
        for (key, weight) in dict {
            accumulated += weight
            if randomValue <= accumulated {
                return key
            }
        }
        
        return dict.keys.first!
    }
    
    // MARK: - Scoring & Collection
    
    private func addScore(_ points: Int) {
        let multiplier = getScoreMultiplier()
        score += Int(Double(points) * multiplier)
        hudNode.updateScore(score)
    }
    
    func collectCoin(_ coin: CoinNode, value: Int = 1) {
        let multiplier = getCoinMultiplier()
        let coinValue = Int(Double(value) * multiplier)
        coins += coinValue
        addScore(coinValue * 10)
        
        stats.totalCoinsCollected += 1
        
        // Visual feedback
        coin.collect()
        hudNode.updateCoins(coins)
        
        // Haptic
        if stats.hapticsEnabled {
            let generator = UIImpactFeedbackGenerator(style: .light)
            generator.impactOccurred()
        }
    }
    
    func collectPowerup(_ powerup: PowerupNode) {
        stats.totalPowerupsCollected += 1
        
        switch powerup.type {
        case .shield:
            activateShield()
        case .speedBoost:
            activateSpeedBoost()
        case .coinMagnet:
            activateCoinMagnet()
        case .doubleCoins:
            activateDoubleCoins()
        case .extraLife:
            addLife()
        }
        
        powerup.collect()
        hudNode.showPowerupIndicator(powerup.type)
        
        if stats.hapticsEnabled {
            let generator = UINotificationFeedbackGenerator()
            generator.notificationOccurred(.success)
        }
    }
    
    private func getCoinMultiplier() -> Double {
        return customizationItems
            .filter { $0.isEquipped }
            .reduce(1.0) { $0 * $1.coinMultiplier }
    }
    
    private func getScoreMultiplier() -> Double {
        return customizationItems
            .filter { $0.isEquipped }
            .reduce(1.0) { $0 * $1.scoreMultiplier }
    }
    
    private func activateShield() {
        witch.isInvincible = true
        witch.invincibilityTimer = PowerupType.shield.duration
        witch.showShieldEffect()
    }
    
    private func activateSpeedBoost() {
        let originalSpeed = witch.baseSpeed
        witch.baseSpeed *= 1.5
        
        run(SKAction.sequence([
            SKAction.wait(forDuration: PowerupType.speedBoost.duration),
            SKAction.run { [weak self] in
                self?.witch.baseSpeed = originalSpeed
            }
        ]))
    }
    
    private func activateCoinMagnet() {
        // Implement magnet effect - attract nearby coins
        hudNode.showMagnetEffect(duration: PowerupType.coinMagnet.duration)
    }
    
    private func activateDoubleCoins() {
        // Double coin values for duration
        hudNode.showDoubleCoinsEffect(duration: PowerupType.doubleCoins.duration)
    }
    
    private func addLife() {
        if witch.health < witch.maxHealth {
            witch.health += 1
            hudNode.updateHealth(witch.health)
        }
    }
    
    // MARK: - Physics Contact
    
    func didBegin(_ contact: SKPhysicsContact) {
        let bodyA = contact.bodyA
        let bodyB = contact.bodyB
        
        // Witch vs Obstacle
        if (bodyA.categoryBitMask == witchCategory && bodyB.categoryBitMask == obstacleCategory) ||
           (bodyB.categoryBitMask == witchCategory && bodyA.categoryBitMask == obstacleCategory) {
            
            let obstacleBody = bodyA.categoryBitMask == obstacleCategory ? bodyA : bodyB
            if let obstacle = obstacleBody.node as? ObstacleNode {
                hitObstacle(obstacle)
            }
        }
        
        // Witch vs Coin
        if (bodyA.categoryBitMask == witchCategory && bodyB.categoryBitMask == coinCategory) ||
           (bodyB.categoryBitMask == witchCategory && bodyA.categoryBitMask == coinCategory) {
            
            let coinBody = bodyA.categoryBitMask == coinCategory ? bodyA : bodyB
            if let coin = coinBody.node as? CoinNode {
                collectCoin(coin)
            }
        }
        
        // Witch vs Powerup
        if (bodyA.categoryBitMask == witchCategory && bodyB.categoryBitMask == powerupCategory) ||
           (bodyB.categoryBitMask == witchCategory && bodyA.categoryBitMask == powerupCategory) {
            
            let powerupBody = bodyA.categoryBitMask == powerupCategory ? bodyA : bodyB
            if let powerup = powerupBody.node as? PowerupNode {
                collectPowerup(powerup)
            }
        }
    }
    
    private func hitObstacle(_ obstacle: ObstacleNode) {
        guard !witch.isInvincible, witch.health > 0 else { return }
        
        witch.health -= obstacle.type.damage
        witch.isInvincible = true
        witch.invincibilityTimer = 1.5
        witch.showHitEffect()
        
        stats.obstacleHitCounts[obstacle.type.rawValue, default: 0] += 1
        
        hudNode.updateHealth(witch.health)
        hudNode.showDamageFlash()
        
        // Knockback
        let knockback = SKAction.moveBy(x: -50, y: 0, duration: 0.1)
        witch.run(knockback)
        
        if stats.hapticsEnabled {
            let generator = UINotificationFeedbackGenerator()
            generator.notificationOccurred(.error)
        }
        
        if witch.health <= 0 {
            gameOver()
        }
    }
    
    // MARK: - Touch Handling
    
    override func touchesBegan(_ touches: Set<UITouch>, with event: UIEvent?) {
        guard let touch = touches.first else { return }
        let location = touch.location(in: self)
        let nodeAtPoint = atPoint(location)
        
        // Handle UI touches
        if nodeAtPoint.name == "pauseButton" {
            pauseGame()
            return
        }
        
        if gameState == .mainMenu {
            if let menuNode = hudNode.mainMenuNode, menuNode.contains(location) {
                handleMainMenuTouch(location, in: menuNode)
                return
            }
            startGame()
            return
        }
        
        if gameState == .paused {
            if let pauseMenu = hudNode.pauseMenuNode, pauseMenu.contains(location) {
                handlePauseMenuTouch(location, in: pauseMenu)
                return
            }
            return
        }
        
        if gameState == .gameOver {
            if let gameOverMenu = hudNode.gameOverMenuNode, gameOverMenu.contains(location) {
                handleGameOverTouch(location, in: gameOverMenu)
                return
            }
            return
        }
        
        // Gameplay touches
        isTouching = true
        touchLocation = location
        
        // Double tap for dash
        if let lastTouchTime = witch.lastTouchTime,
           currentTime - lastTouchTime < 0.3 {
            performDash()
        }
        witch.lastTouchTime = currentTime
    }
    
    override func touchesMoved(_ touches: Set<UITouch>, with event: UIEvent?) {
        guard let touch = touches.first else { return }
        touchLocation = touch.location(in: self)
    }
    
    override func touchesEnded(_ touches: Set<UITouch>, with event: UIEvent?) {
        isTouching = false
    }
    
    override func touchesCancelled(_ touches: Set<UITouch>, with event: UIEvent?) {
        isTouching = false
    }
    
    private func performDash() {
        guard witch.canDash, !witch.isDashing else { return }
        
        witch.performDash()
        witch.canDash = false
        witch.dashCooldownTimer = witch.dashCooldown
        
        hudNode.updateDashCooldown(0)
        
        if stats.hapticsEnabled {
            let generator = UIImpactFeedbackGenerator(style: .heavy)
            generator.impactOccurred()
        }
    }
    
    // MARK: - UI Handlers
    
    private func handleMainMenuTouch(_ location: CGPoint, in menu: SKNode) {
        let nodes = menu.nodes(at: location)
        for node in nodes {
            switch node.name {
            case "startButton": startGame()
            case "shopButton": showShop(.broom)
            case "settingsButton": showSettings()
            case "leaderboardButton": showLeaderboard()
            default: break
            }
        }
    }
    
    private func handlePauseMenuTouch(_ location: CGPoint, in menu: SKNode) {
        let nodes = menu.nodes(at: location)
        for node in nodes {
            switch node.name {
            case "resumeButton": resumeGame()
            case "restartButton": restartGame()
            case "shopButton": 
                resumeGame()
                showShop(.broom)
            case "quitButton": showMainMenu()
            default: break
            }
        }
    }
    
    private func handleGameOverTouch(_ location: CGPoint, in menu: SKNode) {
        let nodes = menu.nodes(at: location)
        for node in nodes {
            switch node.name {
            case "restartButton": restartGame()
            case "shopButton": showShop(.broom)
            case "menuButton": showMainMenu()
            default: break
            }
        }
    }
    
    func showShop(_ category: CustomizationCategory) {
        gameState = .shop(category: category)
        hudNode.showShop(category: category, items: customizationItems, coins: coins) { [weak self] item in
            self?.purchaseItem(item)
        } equipAction: { [weak self] item in
            self?.equipItem(item)
        }
    }
    
    private func purchaseItem(_ item: CustomizationItem) {
        guard coins >= item.cost, !item.isUnlocked else { return }
        
        coins -= item.cost
        if let index = customizationItems.firstIndex(where: { $0.id == item.id && $0.category == item.category }) {
            customizationItems[index].isUnlocked = true
            customizationItems[index].isEquipped = true
            unequipOthers(category: item.category, except: item.id)
        }
        
        hudNode.updateCoins(coins)
        saveGameData()
        witch.applyCustomization(items: customizationItems)
    }
    
    private func equipItem(_ item: CustomizationItem) {
        guard item.isUnlocked else { return }
        
        unequipOthers(category: item.category, except: item.id)
        if let index = customizationItems.firstIndex(where: { $0.id == item.id && $0.category == item.category }) {
            customizationItems[index].isEquipped = true
        }
        
        saveGameData()
        witch.applyCustomization(items: customizationItems)
    }
    
    private func unequipOthers(category: CustomizationCategory, except id: Int) {
        for index in customizationItems.indices {
            if customizationItems[index].category == category && customizationItems[index].id != id {
                customizationItems[index].isEquipped = false
            }
        }
    }
    
    func showSettings() {
        hudNode.showSettings(stats: stats) { [weak self] newStats in
            self?.stats = newStats
            self?.saveGameData()
        }
    }
    
    func showLeaderboard() {
        // Implement Game Center leaderboard
        hudNode.showLeaderboard()
    }
    
    // MARK: - Data Persistence
    
    private func loadGameData() {
        if let data = UserDefaults.standard.data(forKey: "WitchCovenRunStats"),
           let decoded = try? JSONDecoder().decode(GameStats.self, from: data) {
            stats = decoded
        } else {
            stats = GameStats()
            initializeDefaultItems()
        }
        
        if let data = UserDefaults.standard.data(forKey: "WitchCovenRunItems"),
           let decoded = try? JSONDecoder().decode([CustomizationItem].self, from: data) {
            customizationItems = decoded
        } else {
            initializeDefaultItems()
        }
        
        // Ensure equipped items are applied
        witch.applyCustomization(items: customizationItems)
    }
    
    private func initializeDefaultItems() {
        // Brooms
        customizationItems = [
            CustomizationItem(id: 0, name: "Classic Broom", cost: 0, category: .broom, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 1, name: "Swift Broom", cost: 500, category: .broom, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.15, dashCooldownMultiplier: 0.9, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 2, name: "Golden Broom", cost: 1500, category: .broom, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.25, scoreMultiplier: 1.1, healthMultiplier: 1.0),
            CustomizationItem(id: 3, name: "Phantom Broom", cost: 3000, category: .broom, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 4, name: "Starfall Broom", cost: 5000, category: .broom, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.1, dashCooldownMultiplier: 1.0, coinMultiplier: 1.15, scoreMultiplier: 1.15, healthMultiplier: 1.0),
            
            // Coats
            CustomizationItem(id: 0, name: "Classic Coat", cost: 0, category: .coat, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 1, name: "Warm Cloak", cost: 800, category: .coat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.2),
            CustomizationItem(id: 2, name: "Feather Cloak", cost: 2000, category: .coat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 0.8, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 3, name: "Lucky Coat", cost: 3500, category: .coat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.3, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 4, name: "Mystic Robe", cost: 6000, category: .coat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.05, dashCooldownMultiplier: 1.0, coinMultiplier: 1.1, scoreMultiplier: 1.0, healthMultiplier: 1.1),
            
            // Hats
            CustomizationItem(id: 0, name: "Classic Hat", cost: 0, category: .hat, isUnlocked: true, isEquipped: true,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 1, name: "Wide Brim Hat", cost: 600, category: .hat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.2, healthMultiplier: 1.0),
            CustomizationItem(id: 2, name: "Pointy Hat", cost: 1800, category: .hat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 3, name: "Cat Ear Hat", cost: 2500, category: .hat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.0, dashCooldownMultiplier: 1.0, coinMultiplier: 1.2, scoreMultiplier: 1.0, healthMultiplier: 1.0),
            CustomizationItem(id: 4, name: "Crown of Stars", cost: 7000, category: .hat, isUnlocked: false, isEquipped: false,
                            speedMultiplier: 1.1, dashCooldownMultiplier: 1.0, coinMultiplier: 1.0, scoreMultiplier: 1.15, healthMultiplier: 1.15)
        ]
        
        saveCustomizationItems()
    }
    
    private func saveGameData() {
        if let encoded = try? JSONEncoder().encode(stats) {
            UserDefaults.standard.set(encoded, forKey: "WitchCovenRunStats")
        }
        saveCustomizationItems()
    }
    
    private func saveCustomizationItems() {
        if let encoded = try? JSONEncoder().encode(customizationItems) {
            UserDefaults.standard.set(encoded, forKey: "WitchCovenRunItems")
        }
    }
    
    private func clearAllObjects() {
        for obstacle in activeObstacles { obstacle.removeFromParent() }
        for coin in activeCoins { coin.removeFromParent() }
        for powerup in activePowerups { powerup.removeFromParent() }
        
        activeObstacles.removeAll()
        activeCoins.removeAll()
        activePowerups.removeAll()
    }
    
    private func startAmbientAnimation() {
        // Gentle floating animation for main menu
        let float = SKAction.sequence([
            SKAction.moveBy(x: 0, y: 10, duration: 2),
            SKAction.moveBy(x: 0, y: -10, duration: 2)
        ])
        witch.run(SKAction.repeatForever(float))
    }
    
    private func hideMainMenu() {
        hudNode.hideMainMenu()
    }
}

// MARK: - Supporting Classes

class ParallaxLayerConfig {
    let name: String
    let speed: CGFloat
    let textureNames: [String]
    
    init(name: String, speed: CGFloat, textureNames: [String]) {
        self.name = name
        self.speed = speed
        self.textureNames = textureNames
    }
}

class ParallaxLayer: SKNode {
    private let config: ParallaxLayerConfig
    private let sceneSize: CGSize
    private var tiles: [SKSpriteNode] = []
    private let tileWidth: CGFloat
    
    init(config: ParallaxLayerConfig, sceneSize: CGSize) {
        self.config = config
        self.sceneSize = sceneSize
        self.tileWidth = sceneSize.width * 2
        super.init()
        
        createTiles()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    private func createTiles() {
        for i in 0..<3 {
            let textureName = config.textureNames[i % config.textureNames.count]
            let tile = SKSpriteNode(imageNamed: textureName)
            tile.size = CGSize(width: tileWidth, height: sceneSize.height)
            tile.anchorPoint = .zero
            tile.position = CGPoint(x: CGFloat(i) * tileWidth, y: 0)
            tile.zPosition = -10
            addChild(tile)
            tiles.append(tile)
        }
    }
    
    func update(cameraX: CGFloat) {
        let offset = cameraX * config.speed
        
        for tile in tiles {
            let tileRightEdge = tile.position.x + tileWidth
            if tileRightEdge < offset {
                tile.position.x += tileWidth * CGFloat(tiles.count)
            }
        }
        
        position.x = -offset.truncatingRemainder(dividingBy: tileWidth)
    }
}

// Placeholder classes - will be implemented in separate files
class WitchNode: SKSpriteNode {
    var baseSpeed: CGFloat = 400
    var maxSpeed: CGFloat = 1000
    var dashSpeed: CGFloat = 1500
    var dashDuration: TimeInterval = 0.3
    var dashCooldown: TimeInterval = 1.5
    var gravity: CGFloat = 800
    var flyForce: CGFloat = 1200
    var health: Int = 3
    var maxHealth: Int = 3
    var isInvincible: Bool = false
    var invincibilityTimer: TimeInterval = 0
    var isDashing: Bool = false
    var dashTimer: TimeInterval = 0
    var dashCooldownTimer: TimeInterval = 0
    var canDash: Bool = true
    var verticalInput: CGFloat = 0
    var lastTouchTime: TimeInterval?
    
    func applyCustomization(items: [CustomizationItem]) {}
    func setState(_ state: WitchState) {}
    func reset() {}
    func update(_ deltaTime: TimeInterval, verticalInput: CGFloat) {}
    func pauseAnimations() {}
    func resumeAnimations() {}
    func performDash() {}
    func showShieldEffect() {}
    func showHitEffect() {}
}

enum WitchState { case idle, flying, dashing, hurt, dead }

class ObstacleNode: SKSpriteNode {
    let type: ObstacleType
    init(type: ObstacleType) {
        self.type = type
        super.init(texture: nil, color: .clear, size: CGSize(width: 64, height: 64))
    }
    required init?(coder: NSCoder) { fatalError() }
    func setupPhysics(obstacleCategory: UInt32, witchCategory: UInt32) {}
}

class CoinNode: SKSpriteNode {
    func setupPhysics(coinCategory: UInt32, witchCategory: UInt32) {}
    func collect() { removeFromParent() }
}

class PowerupNode: SKSpriteNode {
    let type: PowerupType
    init(type: PowerupType) {
        self.type = type
        super.init(texture: nil, color: .clear, size: CGSize(width: 48, height: 48))
    }
    required init?(coder: NSCoder) { fatalError() }
    func setupPhysics(powerupCategory: UInt32, witchCategory: UInt32) {}
    func collect() { removeFromParent() }
}

class HUDNode: SKNode {
    var mainMenuNode: SKNode?
    var pauseMenuNode: SKNode?
    var gameOverMenuNode: SKNode?
    
    func showMainMenu() {}
    func hideMainMenu() {}
    func startGame() {}
    func updateScore(_ score: Int) {}
    func updateCoins(_ coins: Int) {}
    func updateHealth(_ health: Int) {}
    func updateDistance(_ distance: Int) {}
    func updateSpeed(_ speed: Int) {}
    func updateDashCooldown(_ progress: CGFloat) {}
    func showPauseMenu() {}
    func hidePauseMenu() {}
    func showGameOver(finalScore: Int, coinsEarned: Int, isNewHighScore: Bool) {}
    func showDamageFlash() {}
    func showPowerupIndicator(_ type: PowerupType) {}
    func showMagnetEffect(duration: TimeInterval) {}
    func showDoubleCoinsEffect(duration: TimeInterval) {}
    func showShop(category: CustomizationCategory, items: [CustomizationItem], coins: Int, purchaseAction: @escaping (CustomizationItem) -> Void, equipAction: @escaping (CustomizationItem) -> Void) {}
    func showSettings(stats: GameStats, completion: @escaping (GameStats) -> Void) {}
    func showLeaderboard() {}
}