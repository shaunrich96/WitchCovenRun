//  ObstacleNode.swift
//  WitchCovenRun
//
//  Obstacle nodes with different behaviors

import SpriteKit

class ObstacleNode: SKSpriteNode {
    
    let type: ObstacleType
    private var initialY: CGFloat = 0
    private var lifeTime: TimeInterval = 0
    private var swayPhase: CGFloat = 0
    private var flightPattern: OwlFlightPattern = .straight
    private var isDiving: Bool = false
    private var diveStartY: CGFloat = 0
    private var jumpTimer: TimeInterval = 0
    private var isJumping: Bool = false
    private var jumpPhase: CGFloat = 0
    private var groundY: CGFloat = 0
    private var wakeUpDistance: CGFloat = 300
    private var hasWoken: Bool = false
    
    // Animation textures
    private var idleTextures: [SKTexture] = []
    private var activeTextures: [SKTexture] = []
    
    init(type: ObstacleType) {
        self.type = type
        let texture = SKTexture(imageNamed: type.textureName)
        super.init(texture: texture, color: .clear, size: texture.size())
        
        name = "obstacle_\(type.rawValue)"
        zPosition = 5
        anchorPoint = CGPoint(x: 0.5, y: 0.5)
        
        setupByType()
        loadTextures()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    private func setupByType() {
        switch type {
        case .castleTower:
            setupCastleTower()
        case .scarecrow:
            setupScarecrow()
        case .jackOLantern:
            setupJackOLantern()
        case .blackCat:
            setupBlackCat()
        case .flyingOwl:
            setupFlyingOwl()
        case .jumpingToad:
            setupJumpingToad()
        }
    }
    
    private func setupCastleTower() {
        let segments = Int.random(in: 2...5)
        let towerHeight = CGFloat(segments) * 64
        size = CGSize(width: 80, height: towerHeight)
        anchorPoint = CGPoint(x: 0.5, y: 0.0)
        
        physicsBody = SKPhysicsBody(rectangleOf: CGSize(width: 70, height: towerHeight), center: CGPoint(x: 0, y: towerHeight / 2))
    }
    
    private func setupScarecrow() {
        size = CGSize(width: 64, height: 96)
        physicsBody = SKPhysicsBody(rectangleOf: CGSize(width: 50, height: 80), center: CGPoint(x: 0, y: 10))
        
        swayPhase = CGFloat.random(in: 0...(.pi * 2))
    }
    
    private func setupJackOLantern() {
        let isGiant = Double.random(in: 0...1) < 0.1
        if isGiant {
            setScale(1.5)
            physicsBody = SKPhysicsBody(circleOfRadius: 72)
        } else {
            physicsBody = SKPhysicsBody(circleOfRadius: 48)
        }
    }
    
    private func setupBlackCat() {
        size = CGSize(width: 56, height: 40)
        physicsBody = SKPhysicsBody(rectangleOf: CGSize(width: 50, height: 30), center: CGPoint(x: 0, y: -5))
        groundY = position.y
    }
    
    private func setupFlyingOwl() {
        let patterns: [OwlFlightPattern] = [.straight, .sineWave, .patrol, .diveBomb]
        flightPattern = patterns.randomElement()!
        
        size = CGSize(width: 64, height: 48)
        physicsBody = SKPhysicsBody(rectangleOf: CGSize(width: 56, height: 40))
        
        swayPhase = CGFloat.random(in: 0...(.pi * 2))
        initialY = position.y
    }
    
    private func setupJumpingToad() {
        size = CGSize(width: 56, height: 40)
        physicsBody = SKPhysicsBody(rectangleOf: CGSize(width: 50, height: 30), center: CGPoint(x: 0, y: -5))
        
        groundY = position.y
        jumpTimer = TimeInterval.random(in: 0...2)
    }
    
    private func loadTextures() {
        // Load type-specific textures
        switch type {
        case .castleTower:
            for i in 1...3 { idleTextures.append(SKTexture(imageNamed: "castle_tower_\(i)")) }
        case .scarecrow:
            for i in 1...4 { idleTextures.append(SKTexture(imageNamed: "scarecrow_\(i)")) }
        case .jackOLantern:
            for i in 1...3 { idleTextures.append(SKTexture(imageNamed: "jackolantern_\(i)")) }
            activeTextures = idleTextures
        case .blackCat:
            for i in 1...4 { idleTextures.append(SKTexture(imageNamed: "blackcat_sleep_\(i)")) }
            for i in 1...4 { activeTextures.append(SKTexture(imageNamed: "blackcat_wake_\(i)")) }
        case .flyingOwl:
            for i in 1...6 { idleTextures.append(SKTexture(imageNamed: "owl_fly_\(i)")) }
        case .jumpingToad:
            for i in 1...3 { idleTextures.append(SKTexture(imageNamed: "toad_idle_\(i)")) }
            for i in 1...3 { activeTextures.append(SKTexture(imageNamed: "toad_jump_\(i)")) }
        }
        
        for texture in idleTextures + activeTextures {
            texture.filteringMode = .nearest
        }
        
        // Start appropriate animation
        if !idleTextures.isEmpty {
            let animate = SKAction.animate(with: idleTextures, timePerFrame: 1.0 / 8.0)
            run(SKAction.repeatForever(animate), withKey: "idleAnimation")
        }
    }
    
    func setupPhysics(obstacleCategory: UInt32, witchCategory: UInt32) {
        physicsBody?.categoryBitMask = obstacleCategory
        physicsBody?.contactTestBitMask = witchCategory
        physicsBody?.collisionBitMask = 0
        physicsBody?.isDynamic = false
        physicsBody?.affectedByGravity = false
    }
    
    func update(_ deltaTime: TimeInterval, playerX: CGFloat) {
        lifeTime += deltaTime
        
        // Move with world (handled by parent)
        
        switch type {
        case .castleTower:
            // Static
            break
            
        case .scarecrow:
            updateScarecrow(deltaTime)
            
        case .jackOLantern:
            updateJackOLantern(deltaTime)
            
        case .blackCat:
            updateBlackCat(deltaTime, playerX: playerX)
            
        case .flyingOwl:
            updateFlyingOwl(deltaTime, playerX: playerX)
            
        case .jumpingToad:
            updateJumpingToad(deltaTime)
        }
    }
    
    private func updateScarecrow(_ deltaTime: TimeInterval) {
        // Sway animation
        let sway = sin(CGFloat(lifeTime) * 0.8 * 2 * .pi + swayPhase) * 15
        position.x += sway * CGFloat(deltaTime) * 0.5
        zRotation = sway * 0.02
    }
    
    private func updateJackOLantern(_ deltaTime: TimeInterval) {
        // Pulsing glow
        let pulse = 1.0 + sin(CGFloat(lifeTime) * 1.5 * 2 * .pi) * 0.08
        setScale(pulse)
    }
    
    private func updateBlackCat(_ deltaTime: TimeInterval, playerX: CGFloat) {
        if hasWoken { return }
        
        let distance = abs(playerX - position.x)
        if distance < wakeUpDistance {
            wakeUp()
        }
    }
    
    private func wakeUp() {
        hasWoken = true
        
        removeAction(forKey: "idleAnimation")
        
        // Wake animation
        let wakeAnimate = SKAction.animate(with: activeTextures, timePerFrame: 1.0 / 12.0)
        run(SKAction.sequence([
            wakeAnimate,
            SKAction.run { [weak self] in
                self?.jump()
            }
        ]))
    }
    
    private func jump() {
        let jumpHeight: CGFloat = 150
        let jumpDuration: TimeInterval = 0.8
        
        let jumpUp = SKAction.moveBy(x: 0, y: jumpHeight, duration: jumpDuration / 2)
        jumpUp.timingMode = .easeOut
        let jumpDown = SKAction.moveBy(x: 0, y: -jumpHeight, duration: jumpDuration / 2)
        jumpDown.timingMode = .easeIn
        
        run(SKAction.sequence([jumpUp, jumpDown]))
    }
    
    private func updateFlyingOwl(_ deltaTime: TimeInterval, playerX: CGFloat) {
        switch flightPattern {
        case .straight:
            break
            
        case .sineWave:
            let amplitude: CGFloat = 100
            let frequency: CGFloat = 1.0
            position.y = initialY + sin(CGFloat(lifeTime) * frequency * 2 * .pi + swayPhase) * amplitude
            
        case .patrol:
            let amplitude: CGFloat = 100
            let frequency: CGFloat = 1.0
            position.y = initialY + sin(CGFloat(lifeTime) * frequency * 2 * .pi + swayPhase) * amplitude
            position.x += cos(CGFloat(lifeTime) * frequency * 2 * .pi + swayPhase) * 30 * CGFloat(deltaTime)
            
        case .diveBomb:
            if !isDiving {
                // Check if player is ahead
                if playerX > position.x && playerX - position.x < 400 {
                    startDive()
                } else {
                    // Gentle patrol
                    position.y = initialY + sin(CGFloat(lifeTime) * 0.5 * 2 * .pi + swayPhase) * 30
                }
            } else {
                updateDive(deltaTime)
            }
        }
        
        // Face left
        xScale = -abs(xScale)
    }
    
    private func startDive() {
        isDiving = true
        diveStartY = position.y
        
        // Play dive sound effect
        run(SKAction.playSoundFileNamed("owl_dive.wav", waitForCompletion: false))
    }
    
    private func updateDive(_ deltaTime: TimeInterval) {
        let diveSpeed: CGFloat = 800
        let diveDistance: CGFloat = 250
        
        position.y -= diveSpeed * CGFloat(deltaTime)
        
        if position.y <= diveStartY - diveDistance {
            isDiving = false
            position.y = diveStartY - diveDistance
        }
    }
    
    private func updateJumpingToad(_ deltaTime: TimeInterval) {
        if isJumping {
            jumpPhase += CGFloat(deltaTime) / 0.8
            
            if jumpPhase >= 1.0 {
                land()
            } else {
                // Parabolic jump
                let height = sin(jumpPhase * .pi) * 180
                position.y = groundY + height
            }
        } else {
            jumpTimer += deltaTime
            if jumpTimer >= 2.5 {
                startJump()
            }
        }
    }
    
    private func startJump() {
        isJumping = true
        jumpTimer = 0
        jumpPhase = 0
        
        removeAction(forKey: "idleAnimation")
        let animate = SKAction.animate(with: activeTextures, timePerFrame: 1.0 / 10.0)
        run(SKAction.repeatForever(animate), withKey: "jumpAnimation")
    }
    
    private func land() {
        isJumping = false
        jumpPhase = 0
        jumpTimer = TimeInterval.random(in: 1...3)
        position.y = groundY
        
        removeAction(forKey: "jumpAnimation")
        let animate = SKAction.animate(with: idleTextures, timePerFrame: 1.0 / 8.0)
        run(SKAction.repeatForever(animate), withKey: "idleAnimation")
    }
}

enum OwlFlightPattern {
    case straight
    case sineWave
    case patrol
    case diveBomb
}