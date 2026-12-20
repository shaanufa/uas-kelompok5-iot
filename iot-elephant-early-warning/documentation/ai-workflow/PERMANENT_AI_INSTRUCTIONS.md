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

- **GitHub Copilot**: Automatically reads `.github/copilot-instructions.md` when operating in `iot-elephant-early-warning/`.
- **Antigravity**: Automatically discovers and loads `AGENTS.md` (and `GEMINI.md`) by walking up from the current working directory to the `.git` repository root. Having `AGENTS.md` at the repository root ensures Antigravity loads the pre-task pointer automatically at startup without needing a duplicate `GEMINI.md`.
- **Other `AGENTS.md`-compatible Agents** (e.g., Codex, OpenCode, etc.): Automatically read root `AGENTS.md` or `iot-elephant-early-warning/AGENTS.md`.

## 4. Antigravity Configuration

No manual UI configuration is required. Antigravity natively supports `AGENTS.md` as a directory-based always-on workspace rule (capped at 24 KB per file and deduplicated automatically).

## 5. Validation Results

- `AGENTS.md` exists at repository root and points to `iot-elephant-early-warning/.github/copilot-instructions.md`.
- `iot-elephant-early-warning/AGENTS.md` preserved and points to `.github/copilot-instructions.md`.
- `iot-elephant-early-warning/.github/copilot-instructions.md` updated with the Mandatory Pre-Task Protocol while preserving all existing rules and skill references.
- No duplicate `GEMINI.md` or conflicting rules were created.
- No application code or hardware configurations were modified.

## 6. Remaining Limitations

- **GitHub Copilot at Root**: If an agent session is opened at the `UAS-v2/` root rather than `iot-elephant-early-warning/`, GitHub Copilot only auto-loads `.github/copilot-instructions.md` if it is at the workspace root's `.github/` directory; however, Copilot and other agents that support `AGENTS.md` will still pick up root `AGENTS.md`.
- **Progressive Disclosure**: Agents must still actively read `iot-elephant-early-warning/.github/copilot-instructions.md` and relevant `SKILL.md` files as instructed by `AGENTS.md`.
