# Permanent AI Project Instructions Architecture

## 1. Instruction Architecture

This repository uses a **Single Source of Truth** pattern to ensure every supported AI coding agent follows the same pre-task protocol and project conventions without duplicating large instruction documents:

- **Primary Source of Truth**: `iot-elephant-early-warning/.github/copilot-instructions.md`
  - Contains the Mandatory Pre-Task Protocol, project context, strict project rules, and progressive-disclosure skill index.
- **Root Entry Point**: `AGENTS.md` (at repository root)
  - Minimal, token-efficient pointer directing agents to read `iot-elephant-early-warning/.github/copilot-instructions.md` first, load context selectively, and preserve existing functionality.
- **Subproject Entry Point**: `iot-elephant-early-warning/AGENTS.md`
  - Existing pointer directing agents working inside `iot-elephant-early-warning/` to `.github/copilot-instructions.md`.

## 2. File Locations and Responsibilities

| File | Location | Responsibility |
| :--- | :--- | :--- |
| Primary Instructions | `iot-elephant-early-warning/.github/copilot-instructions.md` | Single source of truth for Mandatory Pre-Task Protocol, project rules, and skill index. |
| Root Agent Entry Point | `AGENTS.md` | Root-level entry point for Antigravity and general AI coding agents; points to primary instructions. |
| Project Agent Entry Point | `iot-elephant-early-warning/AGENTS.md` | Subdirectory-level entry point for agents operating inside `iot-elephant-early-warning/`. |
| Domain Instructions | `iot-elephant-early-warning/.github/instructions/iot-safety-and-architecture.instructions.md` | Existing domain-specific IoT safety and architecture rules. |
| Progressive Skills | `iot-elephant-early-warning/.github/skills/*/SKILL.md` | On-demand skill workflows loaded selectively per task. |

## 3. Agent Compatibility

- **GitHub Copilot**: VS Code documents both `.github/copilot-instructions.md` and `AGENTS.md` as supported project instruction files. With the repository root open, Copilot can use the root `AGENTS.md` pointer; with `iot-elephant-early-warning/` open, its `.github/copilot-instructions.md` is at the workspace-relative supported path.
- **Antigravity**: Its documented directory-scoped rules include `AGENTS.md` in the workspace folder or parent directories up to the repository root. The root `AGENTS.md` therefore points Antigravity to the primary instructions without requiring a second `GEMINI.md` or a separate rule file.
- **Other agents**: Agents whose harness supports `AGENTS.md` can use the root pointer. Discovery and compliance vary by harness; consult that agent's documentation rather than assuming it loads either instruction file.

## 4. Antigravity Configuration

No manual UI configuration is required for a local workspace: Antigravity documents `AGENTS.md` as an automatically discovered, always-on workspace rule. No Antigravity-specific file was added, avoiding a duplicate source of instructions.

To confirm discovery in the Antigravity App, open **Plugins** > **Installed** > **Skills & Rules** and filter for **Rules**, or open **Settings** > select the project under **Projects** > **Customizations**. The official rule documentation also describes the supported paths and loading scope: [Antigravity Rules](https://antigravity.google/docs/rules/).

VS Code's documented supported instruction files and verification workflow are described in [Use custom instructions in VS Code](https://code.visualstudio.com/docs/agent-customization/custom-instructions).

## 5. Validation Results

- `AGENTS.md` exists at repository root and points to `iot-elephant-early-warning/.github/copilot-instructions.md`.
- `iot-elephant-early-warning/AGENTS.md` preserved and points to `.github/copilot-instructions.md`.
- `iot-elephant-early-warning/.github/copilot-instructions.md` updated with the Mandatory Pre-Task Protocol while preserving all existing rules and skill references.
- No duplicate `GEMINI.md` or conflicting rules were created.
- No application code or hardware configurations were modified.
- The primary instruction file's root-relative and project-relative paths both resolve.

## 6. Remaining Limitations

- **Harness and workspace scope**: Automatic discovery depends on the selected agent harness and the folder opened as the workspace. The repository-root `AGENTS.md` is the shared pointer for supported `AGENTS.md` harnesses; the nested Copilot instructions are directly at the expected location when `iot-elephant-early-warning/` is opened as the workspace.
- **Progressive Disclosure**: Agents must still actively read `iot-elephant-early-warning/.github/copilot-instructions.md` and relevant `SKILL.md` files as instructed by `AGENTS.md`.
- **Instruction compliance**: Instruction files guide agents but cannot guarantee that an agent follows them. Verify behavior in a fresh chat for each harness using its documented customization view or request/debug logs.
