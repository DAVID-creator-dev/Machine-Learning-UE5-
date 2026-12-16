# Reinforcement Learning Navigation NPC (Unreal Engine 5.7)
 
## Description
 
Design and training of an NPC through reinforcement learning (RL) in Unreal Engine 5.7, using the **Learning Agents** plugin (PPO algorithm, training through PyTorch).

## Versions and progress

| Version | Content | Status |
|---|---|---|
| **V1** | Reach the goal in an obstacle-free arena | **Done.** Training completed, the agent converges toward the goal (~10-15 min of training) |
| **V2** | Collect an item, then reach the goal (two-phase task) | To do |
| **V3** | V2 on a course with obstacles (raycast observations, difficulty curriculum) | To do, target objective |
| Bonus | Flee from a chasing enemy and reach the goal | If time allows |

## Features (v1)

**Implemented (V1)**

- NPC trained with PPO, no scripted behavior
- Continuous actions in the world frame: direction + speed
- Relative-position and velocity observations
- Shaped reward: progress toward the objective, goal bonus, per-step and out-of-bounds penalties
- Randomized start and goal positions at every episode
- Parallel training: one agent per arena, arenas duplicated in the level

<p align="center">
  <img src="https://raw.githubusercontent.com/DAVID-creator-dev/Machine-Learning-UE5-/refs/heads/main/Docs/Images/V1.gif" alt="Demo">
</p>
