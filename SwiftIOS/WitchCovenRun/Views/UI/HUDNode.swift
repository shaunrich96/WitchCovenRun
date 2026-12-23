//  HUDNode.swift
//  WitchCovenRun
//
//  Heads-up display and menus

import SpriteKit
import UIKit

class HUDNode: SKNode {
    
    // MARK: - Properties
    
    private let sceneSize: CGSize
    private let safeAreaInsets: UIEdgeInsets
    
    // Game HUD elements
    private var scoreLabel: SKLabelNode!
    private var coinsLabel: SKLabelNode!
    private var distanceLabel: SKLabelNode!
    private var speedLabel: SKLabelNode!
    private var healthContainer: SKNode!
    private var heartNodes: [SKSpriteNode] = []
    private var dashCooldownBar: SKSpriteNode!
    private var dashCooldownBackground: SKSpriteNode!
    private var comboLabel: SKLabelNode!
    private var comboContainer: SKNode!
    
    // Menus
    var mainMenuNode: SKNode?
    var pauseMenuNode: SKNode?
    var gameOverMenuNode: SKNode?
    var shopNode: SKNode?
    var settingsNode: SKNode?
    
    // Animations
    private var scorePulseAction: SKAction?
    private var coinPulseAction: SKAction?
    private var damageFlashAction: SKAction?
    
    // Callbacks
    var onShopPurchase: ((CustomizationItem) -> Void)?
    var onShopEquip: ((CustomizationItem) -> Void)?
    
    // MARK: - Initialization
    
    init(size: CGSize) {
        self.sceneSize = size
        self.safeAreaInsets = UIApplication.shared.windows.first?.safeAreaInsets ?? .zero
        super.init()
        
        zPosition = 100
        setupHUD()
        setupAnimations()
    }
    
    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
    
    // MARK: - HUD Setup
    
    private func setupHUD() {
        let topMargin = safeAreaInsets.top + 20
        let sideMargin: CGFloat = 20
        
        // Score (top left)
        scoreLabel = createLabel(text: "0", fontSize: 36, fontColor: .white, alignment: .left)
        scoreLabel.position = CGPoint(x: sideMargin, y: sceneSize.height - topMargin - 20)
        scoreLabel.zPosition = 1
        addChild(scoreLabel)
        
        // Score label background
        let scoreBg = SKShapeNode(rectOf: CGSize(width: 160, height: 50), cornerRadius: 8)
        scoreBg.fillColor = SKColor(white: 0, alpha: 0.5)
        scoreBg.strokeColor = .clear
        scoreBg.position = CGPoint(x: scoreLabel.frame.midX, y: scoreLabel.frame.midY)
        scoreBg.zPosition = 0
        addChild(scoreBg)
        scoreLabel.zPosition = 1
        
        // Coins (top right)
        coinsLabel = createLabel(text: "0", fontSize: 28, fontColor: SKColor(red: 1, green: 0.9, blue: 0, alpha: 1), alignment: .right)
        coinsLabel.position = CGPoint(x: sceneSize.width - sideMargin, y: sceneSize.height - topMargin - 25)
        coinsLabel.zPosition = 1
        addChild(coinsLabel)
        
        // Coin icon
        let coinIcon = SKSpriteNode(imageNamed: "ui_coin")
        coinIcon.size = CGSize(width: 28, height: 28)
        coinIcon.position = CGPoint(x: coinsLabel.frame.minX - 30, y: coinsLabel.frame.midY)
        coinIcon.zPosition = 1
        addChild(coinIcon)
        
        // Coins background
        let coinsBg = SKShapeNode(rectOf: CGSize(width: 120, height: 45), cornerRadius: 8)
        coinsBg.fillColor = SKColor(white: 0, alpha: 0.5)
        coinsBg.strokeColor = .clear
        coinsBg.position = CGPoint(x: sceneSize.width - sideMargin - 60, y: sceneSize.height - topMargin - 22)
        coinsBg.zPosition = 0
        addChild(coinsBg)
        coinIcon.zPosition = 1
        coinsLabel.zPosition = 1
        
        // Distance (below score)
        distanceLabel = createLabel(text: "0m", fontSize: 20, fontColor: .white, alignment: .left)
        distanceLabel.position = CGPoint(x: sideMargin, y: scoreLabel.position.y - 50)
        distanceLabel.zPosition = 1
        addChild(distanceLabel)
        
        // Speed (below distance)
        speedLabel = createLabel(text: "0 km/h", fontSize: 18, fontColor: SKColor(white: 0.8, alpha: 1), alignment: .left)
        speedLabel.position = CGPoint(x: sideMargin, y: distanceLabel.position.y - 25)
        speedLabel.zPosition = 1
        addChild(speedLabel)
        
        // Health hearts (left side, middle)
        setupHealthHearts()
        
        // Dash cooldown bar (left side, below health)
        setupDashCooldown()
        
        // Combo display (center top)
        setupComboDisplay()
    }
    
    private func createLabel(text: String, fontSize: CGFloat, fontColor: SKColor, alignment: SKLabelHorizontalAlignmentMode) -> SKLabelNode {
        let label = SKLabelNode(text: text)
        label.fontName = "Chalkduster"
        label.fontSize = fontSize
        label.fontColor = fontColor
        label.horizontalAlignmentMode = alignment
        label.verticalAlignmentMode = .center
        return label
    }
    
    private func setupHealthHearts() {
        healthContainer = SKNode()
        healthContainer.position = CGPoint(x: 30, y: sceneSize.height / 2 + 50)
        healthContainer.zPosition = 1
        addChild(healthContainer)
        
        for i in 0..<3 {
            let heart = SKSpriteNode(imageNamed: "ui_heart_full")
            heart.size = CGSize(width: 36, height: 36)
            heart.position = CGPoint(x: 0, y: CGFloat(i) * -45)
            heart.zPosition = 1
            heart.name = "heart_\(i)"
            healthContainer.addChild(heart)
            heartNodes.append(heart)
        }
    }
    
    private func setupDashCooldown() {
        let barWidth: CGFloat = 40
        let barHeight: CGFloat = 120
        
        dashCooldownBackground = SKShapeNode(rectOf: CGSize(width: barWidth, height: barHeight), cornerRadius: 8)
        dashCooldownBackground.fillColor = SKColor(white: 0, alpha: 0.5)
        dashCooldownBackground.strokeColor = SKColor(white: 0.5, alpha: 0.5)
        dashCooldownBackground.lineWidth = 2
        dashCooldownBackground.position = CGPoint(x: 30, y: sceneSize.height / 2 - 80)
        dashCooldownBackground.zPosition = 1
        addChild(dashCooldownBackground)
        
        dashCooldownBar = SKSpriteNode(color: SKColor(red: 0.2, green: 0.8, blue: 1.0, alpha: 1.0), size: CGSize(width: barWidth - 4, height: barHeight - 4))
        dashCooldownBar.anchorPoint = CGPoint(x: 0.5, y: 0.0)
        dashCooldownBar.position = CGPoint(x: 30, y: sceneSize.height / 2 - 80 - (barHeight - 4) / 2)
        dashCooldownBar.zPosition = 2
        addChild(dashCooldownBar)
        
        // Dash icon
        let dashIcon = SKSpriteNode(imageNamed: "ui_dash")
        dashIcon.size = CGSize(width: 36, height: 36)
        dashIcon.position = CGPoint(x: 30, y: sceneSize.height / 2 - 80 - barHeight - 20)
        dashIcon.zPosition = 1
        addChild(dashIcon)
    }
    
    private func setupComboDisplay() {
        comboContainer = SKNode()
        comboContainer.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height - safeAreaInsets.top - 80)
        comboContainer.zPosition = 10
        comboContainer.isHidden = true
        addChild(comboContainer)
        
        let bg = SKShapeNode(rectOf: CGSize(width: 200, height: 60), cornerRadius: 12)
        bg.fillColor = SKColor(red: 1, green: 0.5, blue: 0, alpha: 0.9)
        bg.strokeColor = .white
        bg.lineWidth = 3
        bg.zPosition = 0
        comboContainer.addChild(bg)
        
        comboLabel = createLabel(text: "COMBO x1!", fontSize: 28, fontColor: .white, alignment: .center)
        comboLabel.zPosition = 1
        comboContainer.addChild(comboLabel)
    }
    
    private func setupAnimations() {
        // Score pulse
        scorePulseAction = SKAction.sequence([
            SKAction.scale(to: 1.2, duration: 0.1),
            SKAction.scale(to: 1.0, duration: 0.1)
        ])
        
        // Coin pulse
        coinPulseAction = SKAction.sequence([
            SKAction.scale(to: 1.3, duration: 0.1),
            SKAction.scale(to: 1.0, duration: 0.15)
        ])
        
        // Damage flash
        damageFlashAction = SKAction.sequence([
            SKAction.colorize(with: .red, colorBlendFactor: 0.8, duration: 0.05),
            SKAction.colorize(withColorBlendFactor: 0, duration: 0.2)
        ])
    }
    
    // MARK: - HUD Updates
    
    func updateScore(_ score: Int) {
        scoreLabel.text = formatScore(score)
        scoreLabel.run(scorePulseAction!)
    }
    
    func updateCoins(_ coins: Int) {
        coinsLabel.text = "\(coins)"
        coinsLabel.run(coinPulseAction!)
    }
    
    func updateHealth(_ health: Int) {
        for (index, heart) in heartNodes.enumerated() {
            let isFull = index < health
            heart.texture = SKTexture(imageNamed: isFull ? "ui_heart_full" : "ui_heart_empty")
            
            if !isFull {
                heart.run(SKAction.sequence([
                    SKAction.scale(to: 1.3, duration: 0.1),
                    SKAction.scale(to: 1.0, duration: 0.1)
                ]))
            }
        }
    }
    
    func updateDistance(_ distance: Int) {
        distanceLabel.text = "\(distance)m"
    }
    
    func updateSpeed(_ speed: Int) {
        speedLabel.text = "\(speed) km/h"
    }
    
    func updateDashCooldown(_ progress: CGFloat) {
        // progress: 0 = ready, 1 = on cooldown
        let barHeight: CGFloat = 116
        let targetHeight = barHeight * (1.0 - progress)
        
        dashCooldownBar.run(SKAction.resize(toHeight: targetHeight, duration: 0.1))
        
        // Change color based on readiness
        if progress >= 1.0 {
            dashCooldownBar.color = SKColor(red: 0.2, green: 0.8, blue: 1.0, alpha: 1.0)
        } else {
            dashCooldownBar.color = SKColor(red: 0.8, green: 0.4, blue: 0.2, alpha: 1.0)
        }
    }
    
    func showCombo(_ count: Int) {
        comboLabel.text = "COMBO x\(count)!"
        comboContainer.isHidden = false
        comboContainer.setScale(0.5)
        comboContainer.run(SKAction.sequence([
            SKAction.scale(to: 1.1, duration: 0.15),
            SKAction.scale(to: 1.0, duration: 0.1)
        ]))
    }
    
    func hideCombo() {
        comboContainer.run(SKAction.sequence([
            SKAction.scale(to: 0.5, duration: 0.15),
            SKAction.run { [weak self] in
                self?.comboContainer.isHidden = true
            }
        ]))
    }
    
    func showDamageFlash() {
        // Flash the whole HUD area
        let flashNode = SKShapeNode(rectOf: sceneSize)
        flashNode.fillColor = .red
        flashNode.strokeColor = .clear
        flashNode.alpha = 0
        flashNode.zPosition = 50
        addChild(flashNode)
        
        flashNode.run(SKAction.sequence([
            SKAction.fadeAlpha(to: 0.3, duration: 0.05),
            SKAction.fadeOut(withDuration: 0.15),
            SKAction.removeFromParent()
        ]))
    }
    
    func showPowerupIndicator(_ type: PowerupType) {
        let indicator = SKNode()
        indicator.zPosition = 20
        indicator.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2 + 100)
        addChild(indicator)
        
        // Background
        let bg = SKShapeNode(rectOf: CGSize(width: 280, height: 80), cornerRadius: 16)
        bg.fillColor = type.color.withAlphaComponent(0.9)
        bg.strokeColor = .white
        bg.lineWidth = 3
        indicator.addChild(bg)
        
        // Icon
        let icon = SKSpriteNode(imageNamed: type.textureName)
        icon.size = CGSize(width: 50, height: 50)
        icon.position = CGPoint(x: -100, y: 0)
        indicator.addChild(icon)
        
        // Name
        let nameLabel = createLabel(text: type.displayName, fontSize: 24, fontColor: .white, alignment: .left)
        nameLabel.position = CGPoint(x: -60, y: 15)
        indicator.addChild(nameLabel)
        
        // Description
        let descLabel = createLabel(text: type.description, fontSize: 16, fontColor: SKColor(white: 0.9, alpha: 1), alignment: .left)
        descLabel.position = CGPoint(x: -60, y: -15)
        indicator.addChild(descLabel)
        
        // Animate
        indicator.setScale(0.5)
        indicator.alpha = 0
        indicator.run(SKAction.sequence([
            SKAction.group([
                SKAction.scale(to: 1.0, duration: 0.2),
                SKAction.fadeIn(withDuration: 0.2)
            ]),
            SKAction.wait(forDuration: 2.0),
            SKAction.group([
                SKAction.scale(to: 0.8, duration: 0.2),
                SKAction.fadeOut(withDuration: 0.2)
            ]),
            SKAction.removeFromParent()
        ]))
    }
    
    func showMagnetEffect(duration: TimeInterval) {
        // Visual indicator for coin magnet
        let magnetRing = SKShapeNode(circleOfRadius: 60)
        magnetRing.strokeColor = SKColor(red: 1, green: 0.9, blue: 0, alpha: 0.8)
        magnetRing.lineWidth = 3
        magnetRing.zPosition = 15
        magnetRing.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        addChild(magnetRing)
        
        let pulse = SKAction.repeatForever(SKAction.sequence([
            SKAction.scale(to: 1.3, duration: 1.0),
            SKAction.scale(to: 1.0, duration: 1.0)
        ]))
        magnetRing.run(pulse)
        
        run(SKAction.sequence([
            SKAction.wait(forDuration: duration),
            SKAction.run { magnetRing.removeFromParent() }
        ]))
    }
    
    func showDoubleCoinsEffect(duration: TimeInterval) {
        let label = createLabel(text: "2x COINS!", fontSize: 32, fontColor: SKColor(red: 1, green: 0.5, blue: 1, alpha: 1), alignment: .center)
        label.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2 - 100)
        label.zPosition = 20
        label.setScale(0.5)
        addChild(label)
        
        label.run(SKAction.sequence([
            SKAction.group([
                SKAction.scale(to: 1.2, duration: 0.2),
                SKAction.fadeIn(withDuration: 0.2)
            ]),
            SKAction.wait(forDuration: duration - 0.4),
            SKAction.group([
                SKAction.scale(to: 0.8, duration: 0.2),
                SKAction.fadeOut(withDuration: 0.2)
            ]),
            SKAction.removeFromParent()
        ]))
    }
    
    private func formatScore(_ score: Int) -> String {
        if score >= 1_000_000 {
            return String(format: "%.1fM", Double(score) / 1_000_000)
        } else if score >= 1_000 {
            return String(format: "%.1fK", Double(score) / 1_000)
        }
        return "\(score)"
    }
    
    // MARK: - Menu Management
    
    func showMainMenu() {
        mainMenuNode?.removeFromParent()
        
        let menu = SKNode()
        menu.zPosition = 200
        menu.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        mainMenuNode = menu
        addChild(menu)
        
        // Background dim
        let dim = SKShapeNode(rectOf: sceneSize)
        dim.fillColor = SKColor(white: 0, alpha: 0.7)
        dim.strokeColor = .clear
        dim.zPosition = -1
        menu.addChild(dim)
        
        // Title
        let title = createLabel(text: "WITCH COVEN RUN", fontSize: 48, fontColor: SKColor(red: 1, green: 0.4, blue: 1, alpha: 1), alignment: .center)
        title.position = CGPoint(x: 0, y: 180)
        title.fontName = "Chalkduster"
        menu.addChild(title)
        
        // Subtitle
        let subtitle = createLabel(text: "Fly to the Annual Coven Meet!", fontSize: 22, fontColor: .white, alignment: .center)
        subtitle.position = CGPoint(x: 0, y: 130)
        menu.addChild(subtitle)
        
        // High score
        let highScore = UserDefaults.standard.integer(forKey: "WitchCovenRunStats_highScore")
        if highScore > 0 {
            let hsLabel = createLabel(text: "Best: \(formatScore(highScore))", fontSize: 20, fontColor: SKColor(red: 1, green: 0.9, blue: 0, alpha: 1), alignment: .center)
            hsLabel.position = CGPoint(x: 0, y: 90)
            menu.addChild(hsLabel)
        }
        
        // Buttons
        let buttonData = [
            ("startButton", "START", CGPoint(x: 0, y: 0), SKColor(red: 0.2, green: 0.8, blue: 0.4, alpha: 1)),
            ("shopButton", "SHOP", CGPoint(x: 0, y: -70), SKColor(red: 1, green: 0.6, blue: 0, alpha: 1)),
            ("settingsButton", "SETTINGS", CGPoint(x: 0, y: -140), SKColor(red: 0.4, green: 0.6, blue: 1, alpha: 1)),
            ("leaderboardButton", "LEADERBOARD", CGPoint(x: 0, y: -210), SKColor(red: 0.6, green: 0.4, blue: 0.8, alpha: 1))
        ]
        
        for (name, title, position, color) in buttonData {
            let button = createMenuButton(name: name, title: title, color: color)
            button.position = position
            menu.addChild(button)
        }
        
        // Witch preview
        let witchPreview = SKSpriteNode(imageNamed: "witch_idle_1")
        witchPreview.size = CGSize(width: 200, height: 200)
        witchPreview.position = CGPoint(x: 0, y: -300)
        witchPreview.zPosition = 1
        menu.addChild(witchPreview)
        
        // Float animation
        let float = SKAction.sequence([
            SKAction.moveBy(x: 0, y: 15, duration: 2),
            SKAction.moveBy(x: 0, y: -15, duration: 2)
        ])
        witchPreview.run(SKAction.repeatForever(float))
        
        // Animate menu entrance
        menu.setScale(0.8)
        menu.alpha = 0
        menu.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.3),
            SKAction.fadeIn(withDuration: 0.3)
        ]))
    }
    
    func hideMainMenu() {
        mainMenuNode?.run(SKAction.sequence([
            SKAction.group([
                SKAction.scale(to: 0.8, duration: 0.2),
                SKAction.fadeOut(withDuration: 0.2)
            ]),
            SKAction.removeFromParent()
        ]))
        mainMenuNode = nil
    }
    
    func startGame() {
        // HUD is already visible, just ensure it's active
    }
    
    func showPauseMenu() {
        pauseMenuNode?.removeFromParent()
        
        let menu = SKNode()
        menu.zPosition = 200
        menu.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        pauseMenuNode = menu
        addChild(menu)
        
        // Background dim
        let dim = SKShapeNode(rectOf: sceneSize)
        dim.fillColor = SKColor(white: 0, alpha: 0.8)
        dim.strokeColor = .clear
        dim.zPosition = -1
        menu.addChild(dim)
        
        // Title
        let title = createLabel(text: "PAUSED", fontSize: 48, fontColor: .white, alignment: .center)
        title.position = CGPoint(x: 0, y: 120)
        menu.addChild(title)
        
        // Buttons
        let buttonData = [
            ("resumeButton", "RESUME", CGPoint(x: 0, y: 30), SKColor(red: 0.2, green: 0.8, blue: 0.4, alpha: 1)),
            ("restartButton", "RESTART", CGPoint(x: 0, y: -40), SKColor(red: 1, green: 0.6, blue: 0, alpha: 1)),
            ("shopButton", "SHOP", CGPoint(x: 0, y: -110), SKColor(red: 0.4, green: 0.6, blue: 1, alpha: 1)),
            ("quitButton", "MAIN MENU", CGPoint(x: 0, y: -180), SKColor(red: 0.8, green: 0.3, blue: 0.3, alpha: 1))
        ]
        
        for (name, title, position, color) in buttonData {
            let button = createMenuButton(name: name, title: title, color: color)
            button.position = position
            menu.addChild(button)
        }
        
        menu.setScale(0.8)
        menu.alpha = 0
        menu.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.2),
            SKAction.fadeIn(withDuration: 0.2)
        ]))
    }
    
    func hidePauseMenu() {
        pauseMenuNode?.run(SKAction.sequence([
            SKAction.group([
                SKAction.scale(to: 0.8, duration: 0.15),
                SKAction.fadeOut(withDuration: 0.15)
            ]),
            SKAction.removeFromParent()
        ]))
        pauseMenuNode = nil
    }
    
    func showGameOver(finalScore: Int, coinsEarned: Int, isNewHighScore: Bool) {
        gameOverMenuNode?.removeFromParent()
        
        let menu = SKNode()
        menu.zPosition = 200
        menu.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        gameOverMenuNode = menu
        addChild(menu)
        
        // Background dim
        let dim = SKShapeNode(rectOf: sceneSize)
        dim.fillColor = SKColor(white: 0, alpha: 0.85)
        dim.strokeColor = .clear
        dim.zPosition = -1
        menu.addChild(dim)
        
        // Title
        let title = createLabel(text: "RUN COMPLETE", fontSize: 42, fontColor: .white, alignment: .center)
        title.position = CGPoint(x: 0, y: 180)
        menu.addChild(title)
        
        // Final score
        let scoreLabel = createLabel(text: "Score: \(formatScore(finalScore))", fontSize: 36, fontColor: isNewHighScore ? SKColor(red: 1, green: 0.9, blue: 0, alpha: 1) : .white, alignment: .center)
        scoreLabel.position = CGPoint(x: 0, y: 120)
        menu.addChild(scoreLabel)
        
        if isNewHighScore {
            let newHS = createLabel(text: "NEW HIGH SCORE!", fontSize: 24, fontColor: SKColor(red: 1, green: 0.5, blue: 1, alpha: 1), alignment: .center)
            newHS.position = CGPoint(x: 0, y: 85)
            newHS.run(SKAction.repeatForever(SKAction.sequence([
                SKAction.scale(to: 1.1, duration: 0.5),
                SKAction.scale(to: 1.0, duration: 0.5)
            ])))
            menu.addChild(newHS)
        }
        
        // Coins earned
        let coinsLabel = createLabel(text: "+\(coinsEarned) Coins", fontSize: 28, fontColor: SKColor(red: 1, green: 0.9, blue: 0, alpha: 1), alignment: .center)
        coinsLabel.position = CGPoint(x: 0, y: 40)
        menu.addChild(coinsLabel)
        
        // Buttons
        let buttonData = [
            ("restartButton", "RETRY", CGPoint(x: 0, y: -40), SKColor(red: 0.2, green: 0.8, blue: 0.4, alpha: 1)),
            ("shopButton", "SHOP", CGPoint(x: 0, y: -110), SKColor(red: 1, green: 0.6, blue: 0, alpha: 1)),
            ("menuButton", "MAIN MENU", CGPoint(x: 0, y: -180), SKColor(red: 0.6, green: 0.6, blue: 0.6, alpha: 1))
        ]
        
        for (name, title, position, color) in buttonData {
            let button = createMenuButton(name: name, title: title, color: color)
            button.position = position
            menu.addChild(button)
        }
        
        menu.setScale(0.8)
        menu.alpha = 0
        menu.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.3),
            SKAction.fadeIn(withDuration: 0.3)
        ]))
    }
    
    func showShop(category: CustomizationCategory, items: [CustomizationItem], coins: Int, purchaseAction: @escaping (CustomizationItem) -> Void, equipAction: @escaping (CustomizationItem) -> Void) {
        shopNode?.removeFromParent()
        
        self.onShopPurchase = purchaseAction
        self.onShopEquip = equipAction
        
        let menu = SKNode()
        menu.zPosition = 200
        menu.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        shopNode = menu
        addChild(menu)
        
        // Background dim
        let dim = SKShapeNode(rectOf: sceneSize)
        dim.fillColor = SKColor(white: 0, alpha: 0.85)
        dim.strokeColor = .clear
        dim.zPosition = -1
        menu.addChild(dim)
        
        // Title bar
        let titleBar = SKShapeNode(rectOf: CGSize(width: sceneSize.width - 40, height: 80), cornerRadius: 12)
        titleBar.fillColor = SKColor(white: 0.1, alpha: 0.95)
        titleBar.strokeColor = SKColor(white: 0.3, alpha: 1)
        titleBar.lineWidth = 2
        titleBar.position = CGPoint(x: 0, y: sceneSize.height / 2 - 60)
        titleBar.zPosition = 1
        menu.addChild(titleBar)
        
        // Title
        let title = createLabel(text: "CUSTOMIZE", fontSize: 32, fontColor: SKColor(red: 1, green: 0.4, blue: 1, alpha: 1), alignment: .center)
        title.position = CGPoint(x: -80, y: sceneSize.height / 2 - 60)
        menu.addChild(title)
        
        // Coins display
        let coinsLabel = createLabel(text: "\(coins)", fontSize: 24, fontColor: SKColor(red: 1, green: 0.9, blue: 0, alpha: 1), alignment: .right)
        coinsLabel.position = CGPoint(x: sceneSize.width / 2 - 50, y: sceneSize.height / 2 - 60)
        coinsLabel.name = "shopCoinsLabel"
        menu.addChild(coinsLabel)
        
        let coinIcon = SKSpriteNode(imageNamed: "ui_coin")
        coinIcon.size = CGSize(width: 28, height: 28)
        coinIcon.position = CGPoint(x: coinsLabel.frame.maxX + 10, y: sceneSize.height / 2 - 60)
        menu.addChild(coinIcon)
        
        // Category tabs
        let categories: [(CustomizationCategory, String)] = [
            (.broom, "BROOMS"),
            (.coat, "COATS"),
            (.hat, "HATS")
        ]
        
        let tabWidth: CGFloat = 140
        let tabHeight: CGFloat = 50
        let startX = -tabWidth
        
        for (index, (cat, catTitle)) in categories.enumerated() {
            let isSelected = cat == category
            let tab = createTabButton(name: "tab_\(cat.rawValue)", title: catTitle, isSelected: isSelected)
            tab.position = CGPoint(x: startX + CGFloat(index) * (tabWidth + 10), y: sceneSize.height / 2 - 120)
            menu.addChild(tab)
        }
        
        // Items grid
        let categoryItems = items.filter { $0.category == category }
        let itemSize: CGFloat = 160
        let spacing: CGFloat = 20
        let cols = 2
        let startXItems = -(itemSize + spacing) / 2
        let startY = sceneSize.height / 2 - 200
        
        for (index, item) in categoryItems.enumerated() {
            let col = index % cols
            let row = index / cols
            
            let itemNode = createShopItemNode(item: item, coins: coins)
            itemNode.position = CGPoint(
                x: startXItems + CGFloat(col) * (itemSize + spacing),
                y: startY - CGFloat(row) * (itemSize + spacing)
            )
            itemNode.zPosition = 2
            menu.addChild(itemNode)
        }
        
        // Close button
        let closeButton = createMenuButton(name: "closeShop", title: "✕", color: SKColor(red: 0.8, green: 0.3, blue: 0.3, alpha: 1))
        closeButton.size = CGSize(width: 60, height: 60)
        closeButton.position = CGPoint(x: sceneSize.width / 2 - 50, y: sceneSize.height / 2 - 50)
        menu.addChild(closeButton)
        
        menu.setScale(0.9)
        menu.alpha = 0
        menu.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.2),
            SKAction.fadeIn(withDuration: 0.2)
        ]))
    }
    
    func showSettings(stats: GameStats, completion: @escaping (GameStats) -> Void) {
        settingsNode?.removeFromParent()
        
        var mutableStats = stats
        
        let menu = SKNode()
        menu.zPosition = 200
        menu.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        settingsNode = menu
        addChild(menu)
        
        // Background dim
        let dim = SKShapeNode(rectOf: sceneSize)
        dim.fillColor = SKColor(white: 0, alpha: 0.85)
        dim.strokeColor = .clear
        dim.zPosition = -1
        menu.addChild(dim)
        
        // Title
        let title = createLabel(text: "SETTINGS", fontSize: 36, fontColor: .white, alignment: .center)
        title.position = CGPoint(x: 0, y: 200)
        menu.addChild(title)
        
        // Settings options
        let settings: [(String, String, @escaping (inout GameStats) -> Void)] = [
            ("musicVolume", "Music Volume: \(Int(stats.musicVolume * 100))%", { stats in
                stats.musicVolume = min(max(stats.musicVolume + 0.1, 0), 1)
            }),
            ("sfxVolume", "SFX Volume: \(Int(stats.sfxVolume * 100))%", { stats in
                stats.sfxVolume = min(max(stats.sfxVolume + 0.1, 0), 1)
            }),
            ("haptics", "Haptics: \(stats.hapticsEnabled ? "ON" : "OFF")", { stats in
                stats.hapticsEnabled.toggle()
            }),
            ("autoDash", "Auto-Dash: \(stats.autoDashEnabled ? "ON" : "OFF")", { stats in
                stats.autoDashEnabled.toggle()
            })
        ]
        
        for (index, (name, title, action)) in settings.enumerated() {
            let container = SKNode()
            container.position = CGPoint(x: 0, y: 100 - CGFloat(index) * 70)
            
            let label = createLabel(text: title, fontSize: 24, fontColor: .white, alignment: .center)
            container.addChild(label)
            
            let button = SKSpriteNode(color: .clear, size: CGSize(width: 300, height: 50))
            button.name = name
            button.zPosition = 1
            container.addChild(button)
            
            // Tap handler would be in parent scene
            menu.addChild(container)
        }
        
        // Close button
        let closeButton = createMenuButton(name: "closeSettings", title: "DONE", color: SKColor(red: 0.4, green: 0.6, blue: 1, alpha: 1))
        closeButton.position = CGPoint(x: 0, y: -200)
        menu.addChild(closeButton)
        
        menu.setScale(0.9)
        menu.alpha = 0
        menu.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.2),
            SKAction.fadeIn(withDuration: 0.2)
        ]))
    }
    
    func showLeaderboard() {
        // Placeholder for Game Center integration
        let alert = SKNode()
        alert.zPosition = 250
        alert.position = CGPoint(x: sceneSize.width / 2, y: sceneSize.height / 2)
        addChild(alert)
        
        let bg = SKShapeNode(rectOf: CGSize(width: 300, height: 200), cornerRadius: 16)
        bg.fillColor = SKColor(white: 0.1, alpha: 0.95)
        bg.strokeColor = .white
        bg.lineWidth = 2
        alert.addChild(bg)
        
        let title = createLabel(text: "LEADERBOARD", fontSize: 28, fontColor: .white, alignment: .center)
        title.position = CGPoint(x: 0, y: 60)
        alert.addChild(title)
        
        let msg = createLabel(text: "Game Center\nintegration coming soon!", fontSize: 20, fontColor: SKColor(white: 0.7, alpha: 1), alignment: .center)
        msg.position = CGPoint(x: 0, y: 0)
        alert.addChild(msg)
        
        let okButton = createMenuButton(name: "dismissLeaderboard", title: "OK", color: SKColor(red: 0.4, green: 0.6, blue: 1, alpha: 1))
        okButton.position = CGPoint(x: 0, y: -60)
        alert.addChild(okButton)
        
        alert.setScale(0.8)
        alert.alpha = 0
        alert.run(SKAction.group([
            SKAction.scale(to: 1.0, duration: 0.2),
            SKAction.fadeIn(withDuration: 0.2)
        ]))
    }
    
    // MARK: - Button Factory
    
    private func createMenuButton(name: String, title: String, color: SKColor) -> SKNode {
        let container = SKNode()
        container.name = name
        container.zPosition = 1
        
        let buttonWidth: CGFloat = 240
        let buttonHeight: CGFloat = 56
        
        let bg = SKShapeNode(rectOf: CGSize(width: buttonWidth, height: buttonHeight), cornerRadius: 14)
        bg.fillColor = color
        bg.strokeColor = .white
        bg.lineWidth = 2
        bg.name = name
        bg.zPosition = 0
        container.addChild(bg)
        
        let label = createLabel(text: title, fontSize: 24, fontColor: .white, alignment: .center)
        label.name = name
        label.zPosition = 1
        container.addChild(label)
        
        // Press animation will be handled by parent scene
        
        return container
    }
    
    private func createTabButton(name: String, title: String, isSelected: Bool) -> SKNode {
        let container = SKNode()
        container.name = name
        container.zPosition = 1
        
        let tabWidth: CGFloat = 130
        let tabHeight: CGFloat = 44
        
        let bg = SKShapeNode(rectOf: CGSize(width: tabWidth, height: tabHeight), cornerRadius: 10)
        bg.fillColor = isSelected ? SKColor(red: 1, green: 0.4, blue: 1, alpha: 1) : SKColor(white: 0.2, alpha: 0.8)
        bg.strokeColor = isSelected ? .white : SKColor(white: 0.4, alpha: 1)
        bg.lineWidth = isSelected ? 2 : 1
        bg.name = name
        bg.zPosition = 0
        container.addChild(bg)
        
        let label = createLabel(text: title, fontSize: 16, fontColor: .white, alignment: .center)
        label.name = name
        label.zPosition = 1
        container.addChild(label)
        
        return container
    }
    
    private func createShopItemNode(item: CustomizationItem, coins: Int) -> SKNode {
        let container = SKNode()
        container.name = "shopItem_\(item.category.rawValue)_\(item.id)"
        container.zPosition = 1
        
        let itemSize: CGFloat = 150
        
        // Background card
        let card = SKShapeNode(rectOf: CGSize(width: itemSize, height: itemSize), cornerRadius: 16)
        let canAfford = coins >= item.cost && !item.isUnlocked
        let isEquipped = item.isEquipped
        
        if isEquipped {
            card.fillColor = SKColor(red: 1, green: 0.4, blue: 1, alpha: 0.2)
            card.strokeColor = SKColor(red: 1, green: 0.4, blue: 1, alpha: 1)
            card.lineWidth = 3
        } else if item.isUnlocked {
            card.fillColor = SKColor(white: 0.15, alpha: 0.9)
            card.strokeColor = SKColor(white: 0.4, alpha: 1)
            card.lineWidth = 2
        } else if canAfford {
            card.fillColor = SKColor(red: 0.1, green: 0.3, blue: 0.1, alpha: 0.9)
            card.strokeColor = SKColor(red: 0.2, green: 0.8, blue: 0.4, alpha: 1)
            card.lineWidth = 2
        } else {
            card.fillColor = SKColor(white: 0.1, alpha: 0.9)
            card.strokeColor = SKColor(white: 0.3, alpha: 0.5)
            card.lineWidth = 1
        }
        card.zPosition = 0
        container.addChild(card)
        
        // Item preview
        let preview = SKSpriteNode(imageNamed: item.textureName)
        preview.size = CGSize(width: 100, height: 100)
        preview.position = CGPoint(x: 0, y: 15)
        preview.zPosition = 1
        preview.name = container.name
        container.addChild(preview)
        
        // Name
        let nameLabel = createLabel(text: item.name, fontSize: 14, fontColor: .white, alignment: .center)
        nameLabel.position = CGPoint(x: 0, y: -40)
        nameLabel.zPosition = 1
        nameLabel.name = container.name
        container.addChild(nameLabel)
        
        // Cost or status
        let costLabel: SKLabelNode
        if item.isEquipped {
            costLabel = createLabel(text: "EQUIPPED", fontSize: 13, fontColor: SKColor(red: 1, green: 0.4, blue: 1, alpha: 1), alignment: .center)
        } else if item.isUnlocked {
            costLabel = createLabel(text: "OWNED", fontSize: 13, fontColor: SKColor(red: 0.2, green: 0.8, blue: 0.4, alpha: 1), alignment: .center)
        } else {
            costLabel = createLabel(text: "\(item.cost)", fontSize: 16, fontColor: canAfford ? SKColor(red: 1, green: 0.9, blue: 0, alpha: 1) : SKColor(red: 0.8, green: 0.3, blue: 0.3, alpha: 1), alignment: .center)
            costLabel.name = container.name
            
            let coinIcon = SKSpriteNode(imageNamed: "ui_coin")
            coinIcon.size = CGSize(width: 18, height: 18)
            coinIcon.position = CGPoint(x: costLabel.frame.maxX + 5, y: -60)
            coinIcon.zPosition = 1
            coinIcon.name = container.name
            container.addChild(coinIcon)
        }
        costLabel.position = CGPoint(x: 0, y: -60)
        costLabel.zPosition = 1
        container.addChild(costLabel)
        
        // Lock overlay if not unlocked
        if !item.isUnlocked {
            let lock = SKSpriteNode(imageNamed: "ui_lock")
            lock.size = CGSize(width: 40, height: 40)
            lock.position = CGPoint(x: itemSize / 2 - 25, y: itemSize / 2 - 25)
            lock.zPosition = 2
            lock.alpha = 0.7
            container.addChild(lock)
        }
        
        // Equipped checkmark
        if item.isEquipped {
            let check = SKSpriteNode(imageNamed: "ui_check")
            check.size = CGSize(width: 30, height: 30)
            check.position = CGPoint(x: -itemSize / 2 + 20, y: itemSize / 2 - 20)
            check.zPosition = 2
            container.addChild(check)
        }
        
        return container
    }
}

// MARK: - Powerup Extensions

extension PowerupType {
    var displayName: String {
        switch self {
        case .shield: return "MAGIC SHIELD"
        case .speedBoost: return "SPEED BOOST"
        case .coinMagnet: return "COIN MAGNET"
        case .doubleCoins: return "DOUBLE COINS"
        case .extraLife: return "EXTRA LIFE"
        }
    }
    
    var description: String {
        switch self {
        case .shield: return "Invincibility for 8s"
        case .speedBoost: return "50% faster for 6s"
        case .coinMagnet: return "Attract coins for 10s"
        case .doubleCoins: return "2x coin value for 10s"
        case .extraLife: return "Restores 1 heart"
        }
    }
}