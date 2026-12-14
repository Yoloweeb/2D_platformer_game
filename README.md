# Albert's Wild Adventure

A 2D action-platformer with roguelite elements developed in C++ as part of the Programming 1 course at Howest Digital Arts and Entertainment (DAE).

Explore different rooms, collect coins, fight hostile mushrooms and survive the adventure to defeat the giant slime boss.

## Gameplay

Each run takes Albert through a randomly selected sequence of handcrafted levels. Players must navigate platforms, climb ladders, defeat enemies and manage their health before reaching the final boss arena.

Death ends the current run, while defeating the giant slime results in victory. Players can restart and experience a different room combination.

## Features

- 2D platforming with movement, jumping and climbing.
- Procedurally selected handcrafted rooms.
- Four possible level routes.
- Room transitions and backtracking.
- Animated pixel-art characters and enemies.
- Melee combat with directional slash effects.
- Enemy patrol, chase and attack behaviour.
- Giant slime boss with multiple attack patterns.
- Attack telegraphs and recovery phases.
- Player and enemy health systems.
- Collectible coins.
- Title, victory and game-over screens.
- Replayable runs.

## Controls

| Input | Action |
|---|---|
| A / Left Arrow | Move left |
| D / Right Arrow | Move right |
| Space / Up Arrow | Jump |
| W | Climb |
| Mouse Click | Attack |
| R | Restart |

## Technical Implementation

The project was developed using C++ and the Howest DAE Programming 1 framework.

### Core Systems

- **Dynamic 2D tilemap:** Dynamically allocated 18 × 32 grid used for level storage, collision detection and gameplay interactions.
- **Room generation:** Random selection of handcrafted room templates at the beginning of each run.
- **Collision detection:** Tile-based terrain collision and axis-aligned bounding box (AABB) combat collision.
- **Enemy AI:** State-based behaviour for patrolling, chasing and attacking.
- **Boss AI:** Finite state machine controlling attack selection, windup, jumping and recovery.
- **Animation:** Sprite sheet animation with directional textures.
- **Combat:** Attack hitboxes, damage cooldowns and health management.
- **Memory management:** Manual allocation and deallocation of dynamic arrays and texture resources.
- **Game state management:** Separate playing, victory and game-over states.

## Technologies

- C++
- SDL
- OpenGL
- Visual Studio
- Git and GitHub

## Getting Started

1. Clone the repository:

   ```bash
   git clone https://github.com/Yoloweeb/2D_platformer_game.git
   ```

2. Open the project in Visual Studio.
3. Build the project using the provided framework.
4. Run the game.

Make sure the required textures and resource folders remain in their original locations.

## Project Status

**Playable — Core development completed.**

The game includes a complete gameplay loop, from entering the first room to defeating the final boss or dying and restarting the adventure.

**Gameplay Video**



https://github.com/user-attachments/assets/7d15aa63-1c8d-4421-81db-55dfa3c99778



## Developers

**Team DAE12**

- Andy Mai
- Ema Pavlova

**Credit to the asset creators**

- The Pixel Game
- 0x72

## Academic Context

- **Institution:** Howest University of Applied Sciences
- **Programme:** Digital Arts and Entertainment — Game Development
- **Course:** Programming 1
- **Academic Year:** 2026–2027

This project was developed to demonstrate fundamental C++ programming concepts through the creation of a fully playable 2D game.

---

*Albert's Wild Adventure — Every adventure begins with a jump.*
