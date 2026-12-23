//  GameScene+Gamepad.swift
//  WitchCovenRun
//
//  Gamepad input handling extensions

import SpriteKit
import GameController

extension GameScene {
    
    func handleGamepadVerticalInput(_ value: CGFloat) {
        // Map gamepad input (-1 to 1) to vertical movement
        isTouching = value > 0.1
        // In the update loop, verticalInput is used directly
        // We'll store it for the witch update
        witch.verticalInput = value
    }
    
    func handleGamepadFly(_ isPressed: Bool) {
        // Fly button acts like touch
        if isPressed && !isTouching {
            isTouching = true
            witch.lastTouchTime = nil // Allow dash on next press
        } else if !isPressed {
            isTouching = false
        }
    }
    
    func handleGamepadDash() {
        performDash()
    }
    
    func handleGamepadPause() {
        if gameState == .playing {
            pauseGame()
        } else if gameState == .paused {
            resumeGame()
        }
    }
}