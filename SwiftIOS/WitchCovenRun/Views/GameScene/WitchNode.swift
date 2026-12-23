//  WitchNode.swift
//  WitchCovenRun
//
//  Witch character node with animations and physics

import SpriteKit

class WitchNode: SKSpriteNode {
    
    // MARK: - Properties
    
    // Movement
    var baseSpeed: CGFloat = 400
    var maxSpeed: CGFloat = 1000
    var dashSpeed: CGFloat = 1500
    var dashDuration: TimeInterval = 0.3
    var dashCooldown: TimeInterval = 1.5
    var gravity: CGFloat = 800
    var flyForce: CGFloat = 1200
    
    // State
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
    
    // Animation
    private var idleTextures: [SKTexture] = []
    private var flyTextures: [SKTexture] = []
    private var dashTextures: [SKTexture] = []
    private var hurtTextures: [SKTexture] = []
    private var deadTextures: [SKTexture] = []
    
    private var currentState: WitchState = .idle
    private var broomNode: SKSpriteNode!
    private var coatNode: SKSpriteNode!
    private var hatNode: SKSpriteNode!
    private var trailEmitter: SKEmitterNode?
    private var shieldNode: SKSpriteNode?
    
    // Jiggle physics
    private var jiggleTime: TimeInterval = 0
    private let breathFrequency: CGFloat = 2.5
    private let breathAmplitude: CGFloat = 2.0
    private let hairFrequency: CGFloat = 3.2
    private let hairAmplitude: CGFloat = 3.0
    private let clothFrequency: CGFloat = 3.8
    private let clothAmplitude: CGFloat = 2.5
    
    // MARK: - Initialization
    
    init() {
        let texture = SKTexture(imageNamed: "witch_idle_1")
        super.init(texture: texture, color: .clear, size: texture.size())
        
        name = "witch"
        zPosition = 10
        anchorPoint = CGPoint(x: 0.5, y: 0.3) // Slightly above bottom for rotation
        
        setupPhysics()
        loadTextures()
        setupAttachments()
        setupTrail()
        startIdleAnimation()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    private func setupPhysics() {
        let bodySize = CGSize(width: size.width * 0.6, height: size.height * 0.7)
        physicsBody = SKPhysicsBody(rectangleOf: bodySize, center: CGPoint(x: 0, y: size.height * 0.1))
        physicsBody?.categoryBitMask = 0x1 << 0 // witchCategory
        physicsBody?.contactTestBitMask = (0x1 << 1) | (0x1 << 2) | (0x1 << 3) // obstacle | coin | powerup
        physicsBody?.collisionBitMask = 0
        physicsBody?.allowsRotation = false
        physicsBody?.isDynamic = true
        physicsBody?.affectedByGravity = false
        physicsBody?.linearDamping = 0
        physicsBody?.angularDamping = 0
    }
    
    private func loadTextures() {
        // Load animation frames - in production, use texture atlases
        for i in 1...8 {
            idleTextures.append(SKTexture(imageNamed: "witch_idle_\(i)"))
            flyTextures.append(SKTexture(imageNamed: "witch_fly_\(i)"))
        }
        for i in 1...4 {
            dashTextures.append(SKTexture(imageNamed: "witch_dash_\(i)"))
            hurtTextures.append(SKTexture(imageNamed: "witch_hurt_\(i)"))
        }
        deadTextures.append(SKTexture(imageNamed: "witch_dead"))
        
        // Set filtering for pixel art
        for texture in idleTextures + flyTextures + dashTextures + hurtTextures + deadTextures {
            texture.filteringMode = .nearest
        }
    }
    
    private func setupAttachments() {
        // Broom
        broomNode = SKSpriteNode(imageNamed: "broom_0")
        broomNode.anchorPoint = CGPoint(x: 0.8, y: 0.5)
        broomNode.position = CGPoint(x: -size.width * 0.3, y: -size.height * 0.2)
        broomNode.zPosition = -1
        broomNode.setScale(0.8)
        addChild(broomNode)
        
        // Coat
        coatNode = SKSpriteNode(imageNamed: "coat_0")
        coatNode.anchorPoint = CGPoint(x: 0.5, y: 0.1)
        coatNode.position = CGPoint(x: 0, y: size.height * 0.05)
        coatNode.zPosition = 1
        addChild(coatNode)
        
        // Hat
        hatNode = SKSpriteNode(imageNamed: "hat_0")
        hatNode.anchorPoint = CGPoint(x: 0.5, y: 0.0)
        hatNode.position = CGPoint(x: 0, y: size.height * 0.45)
        hatNode.zPosition = 2
        addChild(hatNode)
    }
    
    private func setupTrail() {
        trailEmitter = SKEmitterNode()
        trailEmitter?.particleTexture = SKTexture(imageNamed: "particle_sparkle")
        trailEmitter?.particleBirthRate = 30
        trailEmitter?.particleLifetime = 0.5
        trailEmitter?.particleLifetimeRange = 0.2
        trailEmitter?.particlePositionRange = CGVector(dx: 20, dy: 10)
        trailEmitter?.particleSpeed = -100
        trailEmitter?.particleSpeedRange = 50
        trailEmitter?.particleAlpha = 0.6
        trailEmitter?.particleAlphaRange = 0.3
        trailEmitter?.particleAlphaSpeed = -1.0
        trailEmitter?.particleScale = 0.3
        trailEmitter?.particleScaleRange = 0.1
        trailEmitter?.particleScaleSpeed = -0.3
        trailEmitter?.particleColor = .white
        trailEmitter?.particleColorBlendFactor = 1.0
        trailEmitter?.particleColorSequence = nil
        trailEmitter?.emissionAngle = .pi
        trailEmitter?.emissionAngleRange = .pi / 4
        trailEmitter?.position = CGPoint(x: -size.width * 0.4, y: -size.height * 0.2)
        trailEmitter?.zPosition = -2
        trailEmitter?.targetNode = scene
        addChild(trailEmitter!)
        trailEmitter?.isHidden = true
    }
    
    // MARK: - Public Methods
    
    func applyCustomization(items: [CustomizationItem]) {
        let broom = items.first { $0.category == .broom && $0.isEquipped }
        let coat = items.first { $0.category == .coat && $0.isEquipped }
        let hat = items.first { $0.category == .hat && $0.isEquipped }
        
        if let broom = broom {
            broomNode.texture = SKTexture(imageNamed: "broom_\(broom.id)")
        }
        if let coat = coat {
            coatNode.texture = SKTexture(imageNamed: "coat_\(coat.id)")
        }
        if let hat = hat {
            hatNode.texture = SKTexture(imageNamed: "hat_\(hat.id)")
        }
        
        // Update trail color based on broom
        if let broom = broom {
            updateTrailColor(for: broom.id)
        }
    }
    
    private func updateTrailColor(for broomId: Int) {
        let colors: [Int: SKColor] = [
            0: SKColor(red: 0.6, green: 0.4, blue: 0.2, alpha: 1.0),   // Classic - brown
            1: SKColor(red: 0.2, green: 0.8, blue: 1.0, alpha: 1.0),   // Swift - cyan
            2: SKColor(red: 1.0, green: 0.85, blue: 0.0, alpha: 1.0),  // Golden - gold
            3: SKColor(red: 0.5, green: 0.2, blue: 0.8, alpha: 0.8),   // Phantom - purple
            4: SKColor(red: 1.0, green: 0.5, blue: 1.0, alpha: 1.0)    // Starfall - pink
        ]
        
        trailEmitter?.particleColor = colors[broomId] ?? .white
    }
    
    func setState(_ state: WitchState) {
        guard currentState != state else { return }
        currentState = state
        
        removeAction(forKey: "animation")
        
        switch state {
        case .idle:
            startIdleAnimation()
            trailEmitter?.isHidden = true
        case .flying:
            startFlyAnimation()
            trailEmitter?.isHidden = false
        case .dashing:
            startDashAnimation()
        case .hurt:
            startHurtAnimation()
        case .dead:
            startDeadAnimation()
        }
    }
    
    func reset() {
        health = maxHealth
        isInvincible = false
        invincibilityTimer = 0
        isDashing = false
        dashTimer = 0
        dashCooldownTimer = 0
        canDash = true
        verticalInput = 0
        physicsBody?.velocity = .zero
        alpha = 1.0
        setState(.idle)
    }
    
    func update(_ deltaTime: TimeInterval, verticalInput: CGFloat) {
        self.verticalInput = verticalInput
        
        if isDashing {
            updateDash(deltaTime)
        } else if currentState == .flying || currentState == .idle {
            updateFlight(deltaTime)
        }
        
        updateInvincibility(deltaTime)
        updateJigglePhysics(deltaTime)
        updateAttachments()
        updateTrail()
    }
    
    private func updateFlight(_ deltaTime: TimeInterval) {
        guard let physicsBody = physicsBody else { return }
        
        // Vertical movement
        let targetVY = verticalInput * flyForce
        let currentVY = physicsBody.velocity.dy
        let newVY = currentVY + (targetVY - currentVY) * 0.2
        physicsBody.velocity.dy = newVY
        
        // Clamp vertical position
        if let scene = scene {
            let minY: CGFloat = 80
            let maxY = scene.size.height - 80
            position.y = max(minY, min(maxY, position.y))
        }
    }
    
    private func updateDash(_ deltaTime: TimeInterval) {
        dashTimer -= deltaTime
        
        // Move forward at dash speed
        position.x += dashSpeed * CGFloat(deltaTime)
        
        if dashTimer <= 0 {
            isDashing = false
            setState(.flying)
        }
    }
    
    private func updateInvincibility(_ deltaTime: TimeInterval) {
        if isInvincible {
            invincibilityTimer -= deltaTime
            
            // Flash effect
            let flashSpeed: CGFloat = 20
            alpha = (sin(CGFloat(invincibilityTimer) * flashSpeed) + 1) / 2 * 0.5 + 0.5
            
            if invincibilityTimer <= 0 {
                isInvincible = false
                alpha = 1.0
            }
        }
    }
    
    private func updateJigglePhysics(_ deltaTime: TimeInterval) {
        jiggleTime += deltaTime
        
        // Only apply jiggle when flying or idle
        guard currentState == .flying || currentState == .idle else { return }
        
        // Breathing bob
        let breath = sin(CGFloat(jiggleTime) * breathFrequency * 2 * .pi) * breathAmplitude
        
        // Hair sway
        let hairSway = sin(CGFloat(jiggleTime) * hairFrequency * 2 * .pi) * hairAmplitude
        
        // Cloth sway (coat)
        let clothSway = sin(CGFloat(jiggleTime) * clothFrequency * 2 * .pi + .pi / 2) * clothAmplitude
        
        // Apply to hat (hair)
        hatNode.position.x = hairSway * 0.3
        hatNode.position.y = size.height * 0.45 + breath * 0.2
        hatNode.zRotation = hairSway * 0.02
        
        // Apply to coat (cloth)
        coatNode.position.x = clothSway * 0.5
        coatNode.position.y = size.height * 0.05 + breath * 0.3
        
        // Broom sway
        broomNode.position.y = -size.height * 0.2 + breath * 0.1
        broomNode.zRotation = sin(CGFloat(jiggleTime) * 4 * .pi) * 0.05
    }
    
    private func updateAttachments() {
        // Update flipbook play rate based on speed
        if let action = action(forKey: "animation") as? SKAction,
           action.speed > 0 {
            let speedRatio = min(max(baseSpeed / 400, 0.5), 2.0)
            action.speed = speedRatio
        }
    }
    
    private func updateTrail() {
        trailEmitter?.particleBirthRate = isDashing ? 80 : (currentState == .flying ? 30 : 0)
    }
    
    func performDash() {
        guard canDash, !isDashing else { return }
        
        isDashing = true
        canDash = false
        dashCooldownTimer = dashCooldown
        dashTimer = dashDuration
        
        setState(.dashing)
        
        // Dash boost
        physicsBody?.velocity.dx = dashSpeed
        
        // Screen shake
        if let scene = scene {
            let shake = SKAction.screenShake(amount: 10, oscillations: 10, duration: 0.2)
            scene.camera?.run(shake)
        }
    }
    
    func pauseAnimations() {
        isPaused = true
        trailEmitter?.isPaused = true
    }
    
    func resumeAnimations() {
        isPaused = false
        trailEmitter?.isPaused = false
    }
    
    func showShieldEffect() {
        if shieldNode == nil {
            shieldNode = SKSpriteNode(imageNamed: "effect_shield")
            shieldNode?.zPosition = 5
            shieldNode?.setScale(1.5)
            shieldNode?.alpha = 0.6
            shieldNode?.run(SKAction.repeatForever(SKAction.rotate(byAngle: .pi * 2, duration: 2)))
            addChild(shieldNode!)
        }
        shieldNode?.isHidden = false
        
        // Pulse animation
        let pulse = SKAction.repeatForever(SKAction.sequence([
            SKAction.scale(to: 1.6, duration: 0.5),
            SKAction.scale(to: 1.4, duration: 0.5)
        ]))
        shieldNode?.run(pulse, withKey: "pulse")
    }
    
    func hideShieldEffect() {
        shieldNode?.isHidden = true
        shieldNode?.removeAction(forKey: "pulse")
    }
    
    func showHitEffect() {
        // Red flash
        let flash = SKAction.sequence([
            SKAction.colorize(with: .red, colorBlendFactor: 0.8, duration: 0.05),
            SKAction.colorize(withColorBlendFactor: 0, duration: 0.15)
        ])
        run(flash)
        
        // Particle burst
        let burst = SKEmitterNode()
        burst.particleTexture = SKTexture(imageNamed: "particle_sparkle")
        burst.particleBirthRate = 100
        burst.numParticlesToEmit = 20
        burst.particleLifetime = 0.5
        burst.particlePositionRange = CGVector(dx: 30, dy: 30)
        burst.particleSpeed = 200
        burst.particleSpeedRange = 100
        burst.emissionAngleRange = .pi * 2
        burst.particleScale = 0.4
        burst.particleScaleRange = 0.2
        burst.particleAlpha = 1.0
        burst.particleAlphaSpeed = -2.0
        burst.particleColor = .red
        burst.particleColorBlendFactor = 1.0
        burst.position = .zero
        burst.zPosition = 20
        addChild(burst)
        
        run(SKAction.sequence([
            SKAction.wait(forDuration: 1.0),
            SKAction.run { burst.removeFromParent() }
        ]))
    }
    
    // MARK: - Animations
    
    private func startIdleAnimation() {
        let animate = SKAction.animate(with: idleTextures, timePerFrame: 1.0 / 8.0)
        run(SKAction.repeatForever(animate), withKey: "animation")
    }
    
    private func startFlyAnimation() {
        let animate = SKAction.animate(with: flyTextures, timePerFrame: 1.0 / 12.0)
        run(SKAction.repeatForever(animate), withKey: "animation")
    }
    
    private func startDashAnimation() {
        let animate = SKAction.animate(with: dashTextures, timePerFrame: 1.0 / 15.0)
        run(SKAction.repeatForever(animate), withKey: "animation")
        
        // Trail burst
        trailEmitter?.particleBirthRate = 100
        trailEmitter?.particleLifetime = 0.3
    }
    
    private func startHurtAnimation() {
        let animate = SKAction.animate(with: hurtTextures, timePerFrame: 1.0 / 10.0)
        run(SKAction.sequence([
            animate,
            SKAction.run { [weak self] in
                self?.setState(.flying)
            }
        ]), withKey: "animation")
    }
    
    private func startDeadAnimation() {
        texture = deadTextures.first
        removeAction(forKey: "animation")
        
        // Fall animation
        let fall = SKAction.group([
            SKAction.moveBy(x: -100, y: -300, duration: 1.5),
            SKAction.rotate(byAngle: -.pi, duration: 1.5),
            SKAction.fadeOut(withDuration: 1.5)
        ])
        run(fall)
    }
}

// MARK: - SKAction Extension for Screen Shake

extension SKAction {
    static func screenShake(amount: CGFloat, oscillations: Int, duration: TimeInterval) -> SKAction {
        let action = SKAction.customAction(withDuration: duration) { node, elapsedTime in
            let progress = elapsedTime / CGFloat(duration)
            let damper = 1.0 - progress
            let angle = progress * CGFloat(oscillations) * .pi * 2
            let x = amount * sin(angle) * damper
            let y = amount * cos(angle) * damper
            node.position = CGPoint(x: x, y: y)
        }
        return SKAction.sequence([action, SKAction.run { $0.position = .zero }])
    }
}