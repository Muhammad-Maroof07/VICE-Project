# 🎮 VICE: Project Doom

A fast-paced 2D side-scrolling action-platformer built from scratch in **C++** using **SFML 2.6**. Battle through five distinct multi-screen stages—from an interactive training ground and ancient jungle ruins to a cargo port, treacherous waterfalls, and a final showdown against a multi-phase **Level X Boss**.

---

## 📖 Table of Contents
- [Overview](#-overview)
- [Stages & Environments](#-stages--environments)
- [Weapons & Combat](#-weapons--combat)
- [Enemies & Bosses](#-enemies--bosses)
- [Power-Ups & Pickups](#-power-ups--pickups)
- [Controls & Cheat Keys](#-controls--cheat-keys)
- [Team & Architecture](#-team--architecture)
- [Project Structure](#-project-structure)
- [Installation & Build Instructions](#-installation--build-instructions)

---

## 🌟 Overview

**VICE: Project Doom** combines classic retro arcade platforming with tactical weapon switching, interactive environmental hazards, and persistent progression. Built using procedural C++ and dynamic 2D grid matrices (`char**`), the game manages multi-screen tile states, real-time projectile physics, enemy AI behaviors, save slots, and a persistent top-7 leaderboard without external game engines.

---

## 🗺️ Stages & Environments

The campaign spans **5 stages** (`Stage 2-0` through `Stage 2-4`), each divided into multiple interconnected screens:

| Stage | Name | Screens | Key Mechanics & Hazards |
| :--- | :--- | :---: | :--- |
| **2-0** | **Tutorial** | 2 | Context-sensitive on-screen prompts teaching movement, ladder climbing, weapon switching, and combat. |
| **2-1** | **Jungle** | 4 | Crumbling girders (`C`) that collapse after being stepped on and regenerate over time, plus vertical pillar jumps. |
| **2-2** | **Port** | 5 | Multi-level shipping containers, vertical ladders, and ranged sniper enemies guarding elevated platforms. |
| **2-3** | **Waterfall** | 6 | Breakable vines (`Y`), physics-based pendulum swinging vines (`Z`), deep water zones, and leaping fish. |
| **2-4** | **Level X** | 4 | Moving elevator lifts (`D`), timed electric barriers (`X`), conveyor belts (`K`), water currents (`W`), waterfall forced-ducking (`F`), trap tiles (`Q`), and the **Level X Boss**. |

---

## ⚔️ Weapons & Combat

Switch seamlessly between three tactical weapons using keys `1`, `2`, and `3`:

1. **Whip (`1`)**
   - Unlimited close-range melee attack with multi-frame swing animation.
   - Essential for defeating **bullet-immune** enemies (Crawlers and Jumpers).
2. **Magnum (`2`)**
   - High-velocity firearm with limited ammo (`10` rounds max per refill).
   - **Wall Reflection:** Bullets ricochet once off solid walls/ceilings, allowing trick shots around obstacles.
3. **Grenade (`3`)**
   - Arcing explosive projectile (`3` grenades max per refill) affected by gravity.
   - Detonates on impact with enemies or terrain, dealing **40 area-of-effect (AoE) splash damage** within a `200×200` blast radius.

---

## 👾 Enemies & Bosses

The game features **14 active enemy types** with distinct movement, tracking, and attack patterns:

* **Ground & Agile Enemies:**
  * **Crawler (`0`)** & **Jumper (`1`):** Patrol and leap toward the player; immune to Magnum bullets.
  * **Leopard (`3`):** Stalks the player and performs high-speed pounces when at the same elevation.
  * **Tribal Warrior (`5`):** Charges aggressively when the player enters close range.
  * **Sewer Rat (`13`):** Fast-hopping hazard in Level X.
* **Aerial & Aquatic Enemies:**
  * **Flying Insect (`2`):** Traverses screens in sinusoidal wave patterns.
  * **Leaping Fish (`6`):** Launches out of water pools and fires fireballs at the apex of its jump.
* **Ranged & Heavy Enemies:**
  * **Shooter (`4`):** Fires horizontal energy bolts at intervals.
  * **Level X Minion (`10`), Brute (`11`), & Jack (`12`):** Heavy armored units featuring mid-air projectile attacks and overhead drop slams.
* **3-Phase Level X Boss (`7` → `8` → `9`):**
  * Unlocks on the final screen of Stage 2-4 after defeating 5 enemies.
  * Dynamically transforms across three escalating boss forms (Tank → Armored Boss → Skeleton Boss), firing energy orbs before unlocking the final exit.

---

## 🔋 Power-Ups & Pickups

* **Ammo Crate:** Restores Magnum (`10`) and Grenade (`3`) ammunition.
* **Health Pack:** Restores `+30 HP` (up to `100 HP`).
* **Damage Boost:** Doubles Magnum bullet damage (`10` → `20`) for 10 seconds.
* **Time Slow:** Slows down all enemies and enemy projectiles by 50% for 7 seconds.
* **Double Jump:** Unlocks a mid-air second jump for the remainder of the stage.
* **Regeneration Shield:** Periodically spawns on standable terrain, granting overheal (`extra_hp`) and 75% damage reduction while active.

---

## 🕹️ Controls & Cheat Keys

### Gameplay Controls
| Key | Action |
| :--- | :--- |
| **`Left` / `Right` Arrows** | Move horizontally / Swing on pendulum vines |
| **`Up` / `Down` Arrows** | Climb ladders & vines / Duck |
| **`Space`** | Jump (or Double Jump when unlocked) |
| **`1` / `2` / `3`** | Equip Whip / Magnum / Grenade |
| **`X`** | Attack / Fire equipped weapon |
| **`P` / `R`** | Pause / Resume game |
| **`F5` / `F6` / `F7`** | Save game state to Slot 1, 2, or 3 |
| **`Esc`** | Open in-game menu / Navigate back / Quit |

### Developer & Demo Cheat Keys
| Key | Effect |
| :--- | :--- |
| **`I`** | Toggle **Invincibility** |
| **`U`** | Toggle **Unlimited Ammo** |
| **`N`** | Toggle **No-Gravity Flight** (use Arrow keys to fly freely) |
| **`H`** | Toggle **Companion Helper** (auto-targets nearby enemies) |

---

## 👥 Team & Architecture

The codebase (`vice_project_doom.cpp`) is modularized into self-contained subsystems maintained by three team members:

* **Shared Core Utilities:** Stateless collision and RNG helpers (`is_solid_char`, `is_solid`, `rects_overlap`, `random_number`).
* **Ahmed — World, Level Maps, Pickups & Player Physics:**
  * Dynamic 2D grid generation (`char** lvl`), per-screen tile state persistence (`crumble_screens`, `vine_screens`), platforming collision, ladder/vine physics, Level X environmental mechanics, pickup spawning, and exit transitions.
* **Ali — Enemies, Boss Phases, Weapons & Projectiles:**
  * Enemy spawning and AI state machines, multi-phase boss transformation logic, weapon switching, reflecting bullets, splash-damage grenades, enemy projectiles, and helper AI.
* **Maroof — HUD, Menus, Animation, Save/Load & Main Loop:**
  * Custom bitmap HUD rendering, sprite-sheet frame animation, main menu/level select/pause/end overlays, 3-slot file persistence (`Data/save1.dat`–`save3.dat`), persistent leaderboard (`Data/leaderboard.dat`), audio management, and main game loop orchestration.

---

## 📁 Project Structure

```text
VICE-Project-Doom/
├── vice_project_doom.cpp        # Complete C++ / SFML source code
├── README.md                    # Repository documentation
└── Data/                        # Required runtime assets and save files
    ├── bg.png, bg_jungle.png, bg_port.png, lvlX_bg.png
    ├── block1.png, girder_h.png, girder_v.png, girder_crumble.png, girder_hazard.png
    ├── container.png, mesh.png, rock.png, ladder.png, exit.png
    ├── vine.png, vine_swing.png, water.png, waterfall.png
    ├── player_sheet.png
    ├── crawler.png, jumper.png, insect.png, leopard.png, shooter.png, tribal.png, fish.png
    ├── phase2_tank.png, phase2_boss.png, phase2_skeleton.png, phase2_minion.png
    ├── phase2_brute.png, phase2_jack.png, phase2_rat.png
    ├── bullet.png, grenade.png, whip.png, bolt.png, fireball.png, phase2_orb.png
    ├── pickup_ammo.png, pickup_health.png, pickup_boost.png, pickup_time.png, pickup_doublejump.png
    ├── hud_sheet.png, hud_bg.png
    ├── mus.ogg
    ├── leaderboard.dat
    └── save1.dat .. save3.dat
