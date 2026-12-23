//  CoinNode.swift
//  WitchCovenRun
//
//  Collectible coin node

import SpriteKit

class CoinNode: SKSpriteNode {
    
    private var initialY: CGFloat = 0
    private var lifeTime: TimeInterval = 0
    private var bobAmplitude: CGFloat = 15
    private var bobFrequency: CGFloat = 2.0
    private var spinAction: SKAction?
    private var isCollected: Bool = false
    private var value: Int = 1
    
    init(value: Int = 1) {
        self.value = value
        let texture = SKTexture(imageNamed: "coin_1")
        super.init(texture: texture, color: .clear, size: texture.size())
        
        name = "coin"
        zPosition = 3
        setScale(0.8)
        
        loadTextures()
        setupPhysics()
        startSpinAnimation()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    private func loadTextures() {
        var textures: [SKTexture] = []
        for i in 1...8 {
            textures.append(SKTexture(imageNamed: "coin_\(i)"))
        }
        for texture in textures {
            texture.filteringMode = .nearest
        }
        
        spinAction = SKAction.animate(with: textures, timePerFrame: 1.0 / 12.0)
    }
    
    private func setupPhysics() {
        physicsBody = SKPhysicsBody(circleOfRadius: size.width * 0.4)
        physicsBody?.isDynamic = false
        physicsBody?.affectedByGravity = false
    }
    
    private func startSpinAnimation() {
        guard let spinAction = spinAction else { return }
        run(SKAction.repeatForever(spinAction), withKey: "spin")
    }
    
    func setupPhysics(coinCategory: UInt32, witchCategory: UInt32) {
        physicsBody?.categoryBitMask = coinCategory
        physicsBody?.contactTestBitMask = witchCategory
        physicsBody?.collisionBitMask = 0
    }
    
    func update(_ deltaTime: TimeInterval) {
        lifeTime += deltaTime
        
        // Bobbing motion
        let bob = sin(CGFloat(lifeTime) * bobFrequency * 2 * .pi) * bobAmplitude
        position.y = initialY + bob
    }
    
    func setInitialY(_ y: CGFloat) {
        initialY = y
    }
    
    func collect() {
        guard !isCollected else { return }
        isCollected = true
        
        removeAction(forKey: "spin")
        physicsBody = nil
        
        // Collection animation
        let collect = SKAction.group([
            SKAction.scale(to: 1.5, duration: 0.1),
            SKAction.fadeOut(withDuration: 0.15),
            SKAction.moveBy(x: 0, y: 30, duration: 0.2)
        ])
        
        run(SKAction.sequence([
            collect,
            SKAction.removeFromParent()
        ]))
        
        // Particle effect
        spawnCollectParticles()
    }
    
    private func spawnCollectParticles() {
        let emitter = SKEmitterNode()
        emitter.particleTexture = SKTexture(imageNamed: "particle_sparkle")
        emitter.particleBirthRate = 200
        emitter.numParticlesToEmit = 12
        emitter.particleLifetime = 0.4
        emitter.particlePositionRange = CGVector(dx: 10, dy: 10)
        emitter.particleSpeed = 100
        emitter.particleSpeedRange = 50
        emitter.emissionAngleRange = .pi * 2
        emitter.particleScale = 0.3
        emitter.particleScaleRange = 0.1
        emitter.particleAlpha = 1.0
        emitter.particleAlphaSpeed = -2.5
        emitter.particleColor = SKColor(red: 1.0, green: 0.9, blue: 0.0, alpha: 1.0)
        emitter.particleColorBlendFactor = 1.0
        emitter.position = .zero
        emitter.zPosition = 20
        addChild(emitter)
        
        run(SKAction.sequence([
            SKAction.wait(forDuration: 0.5),
            SKAction.run { emitter.removeFromParent() }
        ]))
    }
}

//  PowerupNode.swift
//  WitchCovenRun
//
//  Powerup collectible node

import SpriteKit

class PowerupNode: SKSpriteNode {
    
    let type: PowerupType
    private var initialY: CGFloat = 0
    private var lifeTime: TimeInterval = 0
    private var bobAmplitude: CGFloat = 25
    private var bobFrequency: CGFloat = 1.5
    private var pulseAction: SKAction?
    private var isCollected: Bool = false
    
    init(type: PowerupType) {
        self.type = type
        let texture = SKTexture(imageNamed: type.textureName)
        super.init(texture: texture, color: .clear, size: texture.size())
        
        name = "powerup_\(type.rawValue)"
        zPosition = 4
        setScale(0.9)
        
        loadTextures()
        setupPhysics()
        startAnimations()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    private func loadTextures() {
        var textures: [SKTexture] = []
        for i in 1...6 {
            textures.append(SKTexture(imageNamed: "powerup_\(type.rawValue)_\(i)"))
        }
        for texture in textures {
            texture.filteringMode = .nearest
        }
        
        pulseAction = SKAction.animate(with: textures, timePerFrame: 1.0 / 10.0)
    }
    
    private func setupPhysics() {
        physicsBody = SKPhysicsBody(circleOfRadius: size.width * 0.45)
        physicsBody?.isDynamic = false
        physicsBody?.affectedByGravity = false
    }
    
    private func startAnimations() {
        // Pulse scale
        let pulse = SKAction.repeatForever(SKAction.sequence([
            SKAction.scale(to: 1.1, duration: 0.8),
            SKAction.scale(to: 0.9, duration: 0.8)
        ]))
        run(pulse, withKey: "pulse")
        
        // Rotate
        let rotate = SKAction.repeatForever(SKAction.rotate(byAngle: .pi * 2, duration: 3.0))
        run(rotate, withKey: "rotate")
        
        // Frame animation
        if let pulseAction = pulseAction {
            run(SKAction.repeatForever(pulseAction), withKey: "frameAnimation")
        }
    }
    
    func setupPhysics(powerupCategory: UInt32, witchCategory: UInt32) {
        physicsBody?.categoryBitMask = powerupCategory
        physicsBody?.contactTestBitMask = witchCategory
        physicsBody?.collisionBitMask = 0
    }
    
    func update(_ deltaTime: TimeInterval) {
        lifeTime += deltaTime
        
        // Bobbing motion
        let bob = sin(CGFloat(lifeTime) * bobFrequency * 2 * .pi) * bobAmplitude
        position.y = initialY + bob
    }
    
    func setInitialY(_ y: CGFloat) {
        initialY = y
    }
    
    func collect() {
        guard !isCollected else { return }
        isCollected = true
        
        removeAllActions()
        physicsBody = nil
        
        // Collection animation
        let collect = SKAction.group([
            SKAction.scale(to: 2.0, duration: 0.15),
            SKAction.fadeOut(withDuration: 0.2),
            SKAction.rotate(byAngle: .pi * 2, duration: 0.2)
        ])
        
        run(SKAction.sequence([
            collect,
            SKAction.removeFromParent()
        ]))
        
        // Particle effect matching powerup color
        spawnCollectParticles()
    }
    
    private func spawnCollectParticles() {
        let emitter = SKEmitterNode()
        emitter.particleTexture = SKTexture(imageNamed: "particle_sparkle")
        emitter.particleBirthRate = 300
        emitter.numParticlesToEmit = 20
        emitter.particleLifetime = 0.6
        emitter.particlePositionRange = CGVector(dx: 15, dy: 15)
        emitter.particleSpeed = 150
        emitter.particleSpeedRange = 80
        emitter.emissionAngleRange = .pi * 2
        emitter.particleScale = 0.4
        emitter.particleScaleRange = 0.15
        emitter.particleAlpha = 1.0
        emitter.particleAlphaSpeed = -1.5
        emitter.particleColor = type.color
        emitter.particleColorBlendFactor = 1.0
        emitter.position = .zero
        emitter.zPosition = 20
        addChild(emitter)
        
        run(SKAction.sequence([
            SKAction.wait(forDuration: 0.7),
            SKAction.run { emitter.removeFromParent() }
        ]))
    }
}