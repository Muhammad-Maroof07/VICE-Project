# VICE: Project Doom

A 2D side-scrolling action-platformer built in **C++** using **SFML 2.6**. Fight across five multi-screen stages—from a guided tutorial and jungle ruins to a cargo port, raging waterfalls, and the multi-phase **Level X Boss** arena.

---

## Team Members & Code Ownership

* **Ahmed — World, Level Maps, Pickups & Player Physics**
  * 2D grid level generation (`char** lvl`), multi-screen tile state persistence (`crumble`, `vine`), crumbling girders, breakable/swinging vines, environmental hazards (conveyors, currents, waterfalls, trap tiles), pickup spawning, and exit transitions.
* **Ali — Enemies, Boss Phases, Weapons & Projectiles**
  * 14 distinct enemy behaviors (crawlers, jumpers, flying insects, leopards, shooters, tribal warriors, leaping fish, brutes, jacks, sewer rats, and the 3-stage Level X Boss), enemy projectiles, player weapons (Whip, reflecting Magnum, splash-damage Grenades), and the companion helper AI.
* **Maroof — HUD, Menus, Animation, Save/Load & Main Game Loop**
  * Sprite-sheet animations, retro HUD rendering, main menu, level select, pause/end screens, 3-slot binary/text save system (`Data/save1.dat`–`save3.dat`), persistent top-7 leaderboard (`Data/leaderboard.dat`), cheat toggles, and SFML window/audio lifecycle.

---

## Features

* **5 Multi-Screen Stages:**
  * **Stage 2-0 (Tutorial):** Interactive movement, ladder, and combat hints.
  * **Stage 2-1 (Jungle):** Crumbling girders and elevated platforming.
  * **Stage 2-2 (Port):** Multi-tier shipping containers and ranged shooters.
  * **Stage 2-3 (Waterfall):** Swinging pendulum vines, breakable vines, and leaping fish.
  * **Stage 2-4 (Level X):** Moving elevator lifts, timed electric barriers, conveyor belts, trap floors, and a 3-phase final boss battle.
* **3 Switchable Weapons:**
  * `1` **Whip:** Fast close-range melee attack (effective against bullet-immune crawlers and jumpers).
  * `2` **Magnum:** Long-range projectile that reflects once off solid walls.
  * `3` **Grenade:** Arcing explosive with area-of-effect splash damage.
* **Power-Ups & Pickups:** Ammo refills, health packs, 2x damage boost, enemy time-slow, double jump, and timed regeneration shields.
* **Save Slots & Leaderboard:** Save progress anytime with `F5`–`F7`, load from the main menu, and record high scores in `Data/leaderboard.dat`.

---

## Controls

| Key | Action |
| :--- | :--- |
| **Left / Right Arrows** | Move / Swing on vines |
| **Up / Down Arrows** | Climb ladders & vines / Duck |
| **Space** | Jump (or Double Jump when unlocked) |
| **1 / 2 / 3** | Switch weapon (Whip / Magnum / Grenade) |
| **X** | Attack / Fire weapon |
| **P / R** | Pause / Resume game |
| **F5 / F6 / F7** | Save game to Slot 1 / 2 / 3 |
| **Esc** | Open menu / Back / Quit |

### Cheat Keys
* **`I`** — Toggle Invincibility
* **`U`** — Toggle Unlimited Ammo
* **`N`** — Toggle No-Gravity Flight (use Arrow keys to fly)
* **`H`** — Toggle Companion Helper Enemy

---

## Project Structure

```text
.
├── vice_project_doom.cpp      # Complete C++ / SFML source code
├── README.md                  # Project documentation
└── Data/                      # Game assets and save files
    ├── bg*.png, lvlX_bg.png   # Stage backgrounds
    ├── block1.png, girder_*.png, rock.png, ladder.png, vine*.png, water*.png, exit.png
    ├── player_sheet.png       # Player sprite sheet
    ├── crawler.png, jumper.png, insect.png, leopard.png, shooter.png, tribal.png, fish.png
    ├── phase2_*.png           # Level X enemies & 3-phase boss sprites
    ├── bullet.png, grenade.png, whip.png, bolt.png, fireball.png
    ├── pickup_*.png           # Power-up sprites
    ├── hud_sheet.png, hud_bg.png
    ├── mus.ogg                # Background music
    ├── leaderboard.dat        # Top 7 persistent scores
    └── save1.dat .. save3.dat # Player save slots
