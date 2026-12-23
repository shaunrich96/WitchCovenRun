//  GameViewController.swift
//  WitchCovenRun
//
//  View controller hosting the SpriteKit game scene

import UIKit
import SpriteKit
import GameController

class GameViewController: UIViewController {
    
    // MARK: - Properties
    
    private var skView: SKView!
    private var gameScene: GameScene!
    
    // Game controller support
    private var controllerObservers: [NSObjectProtocol] = []
    
    // MARK: - Lifecycle
    
    override func viewDidLoad() {
        super.viewDidLoad()
        
        setupSKView()
        setupGameScene()
        setupGameControllerSupport()
        setupNotifications()
    }
    
    override func viewDidLayoutSubviews() {
        super.viewDidLayoutSubviews()
        skView.frame = view.bounds
    }
    
    override var prefersStatusBarHidden: Bool {
        return true
    }
    
    override var prefersHomeIndicatorAutoHidden: Bool {
        return true
    }
    
    override var supportedInterfaceOrientations: UIInterfaceOrientationMask {
        return .portrait
    }
    
    // MARK: - Setup
    
    private func setupSKView() {
        skView = SKView(frame: view.bounds)
        skView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        skView.ignoresSiblingOrder = true
        skView.preferredFramesPerSecond = 60
        
        // Debug options (disable in production)
        #if DEBUG
        skView.showsFPS = true
        skView.showsNodeCount = true
        skView.showsPhysics = false
        skView.showsDrawCount = true
        #endif
        
        view.addSubview(skView)
    }
    
    private func setupGameScene() {
        let sceneSize = skView.bounds.size
        gameScene = GameScene(size: sceneSize)
        gameScene.scaleMode = .aspectFill
        
        skView.presentScene(gameScene)
    }
    
    private func setupGameControllerSupport() {
        // Observe controller connections
        let connectObserver = NotificationCenter.default.addObserver(
            forName: .GCControllerDidConnect,
            object: nil,
            queue: .main
        ) { [weak self] notification in
            self?.configureController(notification.object as? GCController)
        }
        controllerObservers.append(connectObserver)
        
        let disconnectObserver = NotificationCenter.default.addObserver(
            forName: .GCControllerDidDisconnect,
            object: nil,
            queue: .main
        ) { [weak self] notification in
            self?.handleControllerDisconnect(notification.object as? GCController)
        }
        controllerObservers.append(disconnectObserver)
        
        // Check for already connected controllers
        for controller in GCController.controllers() {
            configureController(controller)
        }
        
        // Start wireless controller discovery
        GCController.startWirelessControllerDiscovery { }
    }
    
    private func configureController(_ controller: GCController?) {
        guard let controller = controller else { return }
        
        // Extended gamepad (console-style)
        if let extendedGamepad = controller.extendedGamepad {
            extendedGamepad.valueChangedHandler = { [weak self] (gamepad: GCExtendedGamepad, element: GCControllerElement) in
                self?.handleGamepadInput(gamepad, element: element)
            }
        }
        // Micro gamepad (Apple TV remote style)
        else if let microGamepad = controller.microGamepad {
            microGamepad.valueChangedHandler = { [weak self] (gamepad: GCMicroGamepad, element: GCControllerElement) in
                self?.handleMicroGamepadInput(gamepad, element: element)
            }
        }
        #if os(iOS)
        // iOS on-screen gamepad
        else if let gamepad = controller.gamepad {
            gamepad.valueChangedHandler = { [weak self] (gamepad: GCGamepad, element: GCControllerElement) in
                self?.handleGamepadInput(gamepad, element: element)
            }
        }
        #endif
    }
    
    private func handleControllerDisconnect(_ controller: GCController?) {
        // Handle disconnect - game will fall back to touch controls
    }
    
    private func handleGamepadInput(_ gamepad: GCExtendedGamepad, element: GCControllerElement) {
        guard let scene = gameScene else { return }
        
        // Left stick / D-pad for vertical movement
        if element == gamepad.leftThumbstick || element == gamepad.dpad {
            let yValue = gamepad.leftThumbstick.yAxis.value
            let dpadY = gamepad.dpad.yAxis.value
            let verticalInput = yValue != 0 ? CGFloat(yValue) : CGFloat(dpadY)
            
            // Forward to scene's touch handling logic
            scene.handleGamepadVerticalInput(verticalInput)
        }
        
        // A button / bottom face button for fly
        if element == gamepad.buttonA {
            if gamepad.buttonA.isPressed {
                scene.handleGamepadFly(true)
            } else {
                scene.handleGamepadFly(false)
            }
        }
        
        // B button / right face button for dash
        if element == gamepad.buttonB {
            if gamepad.buttonB.isPressed {
                scene.handleGamepadDash()
            }
        }
        
        // Start button for pause
        if element == gamepad.buttonStart {
            if gamepad.buttonStart.isPressed {
                scene.handleGamepadPause()
            }
        }
    }
    
    private func handleMicroGamepadInput(_ gamepad: GCMicroGamepad, element: GCControllerElement) {
        // Similar handling for micro gamepad
    }
    
    private func setupNotifications() {
        NotificationCenter.default.addObserver(
            self,
            selector: #selector(handleWillResignActive),
            name: UIApplication.willResignActiveNotification,
            object: nil
        )
        
        NotificationCenter.default.addObserver(
            self,
            selector: #selector(handleDidBecomeActive),
            name: UIApplication.didBecomeActiveNotification,
            object: nil
        )
    }
    
    @objc private func handleWillResignActive() {
        // Pause game when app goes to background
        gameScene?.pauseGame()
    }
    
    @objc private func handleDidBecomeActive() {
        // Resume handled by user interaction
    }
    
    deinit {
        for observer in controllerObservers {
            NotificationCenter.default.removeObserver(observer)
        }
        NotificationCenter.default.removeObserver(self)
        GCController.stopWirelessControllerDiscovery()
    }
}