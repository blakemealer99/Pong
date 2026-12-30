# Pong — C++ / raylib

A local two-player paddle-and-ball game built with C++ and raylib as part of my Software & AI Performance Engineering Career Roadmap. My goal with this project was not only to build a playable game, but also to learn how to measure runtime performance, identify issues, and organize reusable gameplay logic.

**Developer:** Blake Mealer · Mealer Interactive

## Gameplay

Two players compete to reach 10 points. Each point resets the ball to the center of the screen. Subsequent serves use randomized launch angles while maintaining a consistent starting speed of 320 pixels per second. Longer rallies gradually increase the ball's speed up to 550 pixels per second.

- Local two-player gameplay
- Delta-time-based movement
- Circle-to-rectangle paddle collision detection and wall rebounds
- Scoring, win detection, and restart functionality
- Menu, playing, paused, and game-over states
- Randomized ball resets and rally-based acceleration
- On-screen performance metrics and a repeatable collision microbenchmark

## Controls

| Input | Action |
| --- | --- |
| W / S | Move player 1 up / down |
| Up / Down arrows | Move player 2 up / down |
| Space | Start the game |
| P | Pause or resume |
| R | Restart after game over |
| F1 | Toggle detailed performance metrics |
| F2 | Reset frame-time statistics |
| F3 | Run the collision benchmark while paused |
| Esc | Exit the game |

## Technical implementation

| Component | Implementation |
| --- | --- |
| Language | C++ |
| Graphics and input | raylib |
| Development environment | Visual Studio, Windows, x64 |
| Window resolution | 800 × 600 |
| Target frame rate | 60 FPS |
| Gameplay timing | `GetFrameTime()` |
| Performance timing | `std::chrono::steady_clock` |
| Ball collision | `CheckCollisionCircleRec()` |
| Game state | `enum GameState` |

Gameplay updates are gated by the `PLAYING` state, allowing the game to pause while continuing to render. Paddle movement and drawing are separated into reusable functions, and ball reset logic is centralized in `ResetBall()`.

Randomized reset angles are selected within 40 degrees of either horizontal direction, excluding exactly horizontal launches. Consecutive reset angles are separated by at least 30 degrees. The velocity components are calculated using sine and cosine so the selected angle does not change the ball's initial speed.

## Runtime performance monitoring

The game includes an in-game performance display to help distinguish frame pacing from gameplay update cost.

| Metric | Unit |
| --- | --- |
| Frame rate | FPS |
| Current, average, minimum, and maximum frame time | ms |
| Frame count | Frames |
| Current, average, and maximum measured gameplay update duration | µs |
| Rally duration | s |
| Ball speed | px/s |

At a target of 60 FPS, the available frame-time budget is approximately 16.67 ms. Frame time includes the effects of frame pacing and is not equivalent to the CPU time spent updating gameplay. The update timer measures a portion of the gameplay logic rather than the entire frame or GPU rendering.

## Collision microbenchmark

I created a deterministic benchmark to compare the cost of circle-to-rectangle collisions in Debug and Release builds. The benchmark performs 1,000,000 checks against a fixed paddle rectangle using a repeating grid of ball positions. Timing includes the loop, position calculation, collision function, and collision counting.

### Recorded results

Each build configuration was tested three times. All measurements below are elapsed wall-clock time in milliseconds.

| Trial | Debug (ms) | Release (ms) |
| --- | ---: | ---: |
| 1 | 15.875300 | 15.426200 |
| 2 | 15.080400 | 15.167300 |
| 3 | 14.691400 | 14.637200 |
| **Mean** | **15.215700** | **15.076900** |
| Minimum | 14.691400 | 14.637200 |
| Maximum | 15.875300 | 15.426200 |
| Sample standard deviation | 0.603435 | 0.402193 |

### Summary

| Metric | Debug | Release |
| --- | ---: | ---: |
| Checks per trial | 1,000,000 | 1,000,000 |
| Collisions detected per trial | 343,776 | 343,776 |
| Collision rate | 34.3776% | 34.3776% |
| Mean elapsed time | 15.2157 ms | 15.0769 ms |
| Mean time per iteration | 15.22 ns | 15.08 ns |
| Estimated throughput | 65.72 million checks/s | 66.33 million checks/s |

The Release build completed the workload approximately **0.91% faster** in mean elapsed time, corresponding to a speedup of about **1.009×**. Both builds reported the same number of collisions across all trials, showing consistent results for this test workload.

The difference between the average times is small relative to the observed run-to-run variability. With only three trials per configuration, these results do not establish a meaningful optimization advantage. The benchmark measures a specific workload on one development system and should not be interpreted as a general raylib performance guarantee.

### Reproducing the benchmark

1. Build the project in the x64 Debug configuration.
2. Launch the game without attaching the debugger (Ctrl+F5 in Visual Studio).
3. Press Space to start, then P to pause.
4. Press F3 to execute the benchmark and check the console output.
5. Repeat for multiple trials, then follow the same procedure in x64 Release.
6. For a more rigorous comparison, perform warm-up runs, collect more samples, record the hardware and build settings, and keep the test conditions consistent.

The per-iteration time in the table is calculated from total elapsed milliseconds divided by the number of checks, then converted to nanoseconds. This includes benchmark loop overhead; it is not an isolated measurement of the collision function alone.

## Build and run

### Requirements

- Windows with Visual Studio and the Desktop development with C++ workload
- A compatible x64 raylib installation and its required dependencies
- Git (for cloning the repository)

Clone the repository:

```bash
git clone https://github.com/blakemealer99/Pong.git
cd Pong
```

1. Open `Pong.slnx` in Visual Studio.
2. Select the x64 platform and Debug or Release configuration.
3. If needed, configure the raylib include directories, library directories, and linker dependencies for your installation.
4. Build the solution and launch it with Ctrl+F5.

## Lessons learned

- Separating initialization, update logic, and rendering helps prevent game-state bugs.
- Delta time keeps movement independent of the target frame rate.
- Trigonometric velocity components preserve speed when changing launch direction.
- A deterministic benchmark makes it possible to compare correctness and timing across builds.
- Debug and Release comparisons need sufficient sampling before drawing conclusions about performance.
- Refactoring repetitive logic into functions makes the code easier to maintain and test.

## Further improvements

- Verify paddle boundary handling after refactoring and test collision behavior at higher speeds.
- Make the performance-statistics reset consistent across frame and update metrics.
- Expand the benchmark to cover more trials and additional workloads, and improve measurement-unit labels in the console and HUD.
- Package a standalone playable build for convenient distribution.

This project is part of my ongoing effort to build a portfolio of software development and performance engineering projects, progressing from fundamental gameplay systems to more complex performance analysis and systems programming.
