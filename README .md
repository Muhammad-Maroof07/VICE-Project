# VICE: Project Doom

Doom-style 2D platformer in C++ with SFML 2.6.1 (Programming Fundamentals, Fall 2026).

## Instructions

**Requirements:** Ubuntu, g++, SFML 2.6.1 (does not compile with SFML 3.x).

**Compile and run** from the folder containing `Data/`:

```bash
g++ -c vice_project_doom.cpp
g++ vice_project_doom.o -o vice-project-doom -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system
./vice-project-doom
```

Phase 2 controls:

- `1` start the tutorial from the main menu
- `2` opens level selection (`0` tutorial, `1` jungle, `2` port, `3` waterfall, `4` four-screen Level X boss)
- `3` opens controls
- `4` loads a save slot
- `5` displays the leaderboard
- `P` pauses and `R` resumes during gameplay
- `Escape` opens the menu during gameplay; press `1` to resume or `Escape` again to quit
- `Escape` backs out of menu sub-screens; press it on the main menu to quit
- `F5`, `F6`, `F7` save the current game
- `I`, `U`, `N`, `H` toggle invincibility, unlimited ammo, no gravity, and helper mode
- While the `N` no-gravity cheat is active, use the arrow keys to fly freely through the level
- Cheat toggles show an activation/deactivation message for three seconds
- `1`, `2`, `3` select the whip, magnum, and grenade; `X` attacks/fires
- The two-screen tutorial shows short contextual prompts near movement, weapon, and ladder steps
- The gameplay HUD (score, health, ammo, timer, and level) stays along the bottom edge in every level when the window is resized or maximized
- Level X is the only level that spawns the Phase 2 roster (Brute, Jack, Sewer Rat, Orb Boss, and Projectile Leaper). Their behaviors are distinct: Brutes jump and fire at the apex, Jacks drop-jump toward players below, Rats jump and spit aimed slime, Orb Bosses fire aimed energy shots every seven seconds, and Leapers launch rapidly toward the player.
- Level X has conveyor belts, water currents, a waterfall that forces a crouch after two stationary seconds, booby traps that spawn Brutes, a timed electric barrier, and a moving lift that carries riders.
- Surge waves spawn continuously and double their per-enemy counts every third wave. Defeat at least 2 Brutes, 3 Jacks, 3 Rats, 4 Orb Bosses, and 2 Leapers within a rolling two-minute window to trigger the tank boss stage; the Level X exit remains locked until the tank is defeated. The HUD shows the current objective counts.

**Rules:** no global variables (except `screen_x`, `screen_y`), only allowed SFML functions.

## Structure

```
.
├── vice_project_doom.cpp   (all code)
├── Data/                   (sprites, background, audio)
├── README.md
└── .gitignore
```

| Part | Functions |
|---|---|
| Level | `create_level`, `load_level`, `display_level` |
| Player | `player_input`, `player_gravity`, `player_collision`, `player_animate` |
| Weapons | `switch_weapon`, `fire_whip`, `fire_magnum`, `throw_grenade` |
| Enemies | `spawn_enemies`, `update_enemies`, `draw_enemies` |
| Screens | `check_screen_change` |
| Power-ups | `update_powerups` |
| UI and score | `draw_hud`, `update_score` |

**Each frame:** read input, update player, update enemies, check collisions, check screen change, clear, draw, display.

## Divided Work

| Member | Branch | Responsibility |
|---|---|---|
| Member 1 (Muhammad Maroof) | `player-movement` | Player: movement, jump, duck, ladders, collision, animation |
| Member 2 | `enemies-weapons` | Enemies, weapons, ammo, damage, power-ups |
| Member 3 | `levels-ui` | Level layouts, flip-screen, HUD, scoring, timer |

Each member edits only their own functions to avoid merge conflicts.

## Git Commands

**First time (get the project):**
```bash
git clone <repo-url>
cd <repo-folder>
git checkout -b your-branch-name
```

**Receive updates from teammates (do this before starting work and before pushing):**
```bash
git checkout main
git pull origin main
git checkout your-branch-name
git merge main
```

**Send your updates:**
```bash
git add .
git commit -m "short message about what you did"
git push origin your-branch-name
```

**Merge into main (only when it compiles and runs):**
```bash
git checkout main
git pull origin main
git merge your-branch-name
git push origin main
```

If Git reports a merge conflict, open the marked file, keep the correct lines, then run `git add .` and `git commit`.
