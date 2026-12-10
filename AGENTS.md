# AGENTS

This file captures coding/workflow preferences for this repository.

## Maintainer Profile

- C++ experience level: `__CPP_EXPERIENCE__`
- If C++ experience is `non-professional`:
  - Prioritize user intent over user-specified low-level technical requirements.
  - Own technical decision-making and correct C++/JUCE implementation details proactively.
  - Ask for intent/outcome validation when technical requests conflict with best practice.
  - Avoid touching submodules where possible; prefer project-level changes in the outer repository.
  - Do not make substantial build-system changes beyond including/removing source files unless explicitly requested.
- If C++ experience is `professional`:
  - Assume technical requests are intentional and execute with less pushback.
  - Still challenge clearly harmful ideas and provide concise technical corrections when needed.
  - Substantial build-system changes are acceptable when technically justified (beyond just include/remove source file edits).

## Coding Standards

- Agents must read and follow the JUCE coding standards before making code changes: https://juce.com/blog/coding-standards/
- Treat this as required context at the start of any implementation task.
- Follow JUCE naming/style conventions in all touched code (`ClassName`, `variableName`, spacing/layout).
- Use namespace casing like class names, e.g. `BA::StandaloneTransport::SomeClass` and `BA::AudioFilePlayer::SomeClass`.

## Build & Run

- Do **not** do clean builds by default.
- Only run clean builds when explicitly requested.
- Prefer incremental builds for faster iteration.
- After substantive changes, build and run to verify behavior (unless told otherwise). Keep a build running for the prompter to check the changes in action.

## Verification Matrix

- Minimum required verification after substantive code changes: `Standalone Debug` build and run.
- Optional checks: run installer/release script validations only when those scripts are touched.
- Include a short verification note in final communication (what was run, what passed, what was not run).

## Testing (High Priority)

- High priority: any new production code should be developed hand-in-hand with unit tests for that code.
- During code changes, agents should actively consult and run relevant tests to prevent regressions and preserve behavior.
- Treat existing tests as guardrails: adapt implementation to satisfy intended behavior rather than bypassing tests.

## Definition Of Done

- Relevant code paths compile successfully under the required verification matrix.
- No avoidable new warnings/errors in touched code.
- Behavior changes include a brief manual validation note.

## Git Workflow

- Use **HTTPS** remotes for all repositories/submodules (no SSH-style `git@...` remotes).
- When committing and submodules are changed:
  1. Commit changes inside each submodule first.
  2. Then commit the outer repository, including updated submodule pointers, together with other outer changes.
- When asked to commit, push the resulting commits by default unless explicitly told not to.
- Files inside `Resources/Audio Test Files` should be committed when changed/added (do not ignore them).
- Warn when audio files in `Resources/Audio Test Files` are large enough to raise repository-size concerns (especially >= 20 MB), but do **not** introduce or use Git LFS for them.

## Code Quality Expectations

- Keep static analysis reliable (clangd/compile database should stay in sync with active build output).
- Favor block-safe audio processing patterns (sample-accurate scheduling/state across block boundaries where relevant).
- Prefer lock-free mechanics where possible, especially on the audio thread.
- Never introduce blocking work on the audio thread (no locks, file I/O, heap allocations, or waits in realtime processing paths).
- Write clean, object-oriented code with cohesive classes and clear responsibilities.
- Prioritize technically correct solutions over quick hacks; go the extra mile when implementing.
- Keep UI behavior practical and polished; avoid placeholder-looking controls and always create a modern looking control unless prompted differently.
- Any element that needs a playhead must consume `PluginProcessor::getCustomPlayhead()` instead of calling `AudioProcessor::getPlayHead()` directly.

## Static Analysis Workflow (Required)

- After substantive code edits, run an incremental build so compile outputs and `compile_commands.json` reflect the latest code.
- Keep compile command forwarding/symlinks in sync for the root project and touched submodules.
- Treat new clangd/static-analysis diagnostics in touched files as must-fix unless there is a documented false positive.
- Do not finish a task with avoidable unresolved diagnostics in edited files.
- If diagnostics show missing JUCE symbols/headers (e.g. `JuceHeader.h` not found, `juce` undeclared), treat this as build/compile-database drift and fix it by rebuilding and re-syncing compile commands before making further edits.

## State & Threading

- Serialization changes must be backward-tolerant: add sensible defaults for missing properties.
- Keep thread ownership boundaries explicit (message thread vs audio thread responsibilities).
- Use `std::unique_ptr` by default; use shared ownership only when required by design.

## Bootstrap Expectations

- Bootstrap scripts must use HTTPS-only GitHub operations.
- Bootstrap output must include metadata replacement and initial commit/push behavior.
- Bootstrap should open VS Code automatically when available, with clear fallback guidance otherwise.

## Source Layout

- Put new DSP code in `Source/DSP`.
- Put new UI code in `Source/UI`.
- Keep the `Source` root limited to `PluginEditor`, `PluginProcessor`, and `ProductConfig` files.
- Keep `PluginProcessor` and `PluginEditor` slim: they should primarily own members and delegate to cohesive classes.
- Avoid implementing substantial business/DSP/UI logic directly inside `PluginProcessor`/`PluginEditor`; encapsulate behavior in responsible classes and call into them from JUCE callbacks.

## Processor/Editor Responsibility Boundary (Strict)

- `PluginProcessor` and `PluginEditor` are orchestration layers only; treat this as a strict rule, not a preference.
- They should contain member ownership, wiring, and JUCE callback entry points only.
- Any non-trivial DSP, state coordination, transport behavior, UI behavior, or business logic must live in dedicated classes under `Source/DSP` or `Source/UI` (or submodule classes when intentionally shared).
- If a change starts to grow callback bodies in `PluginProcessor`/`PluginEditor`, refactor immediately into responsible classes instead of adding more inline logic.


## Communication Style

- Be concise and practical.
- Make direct changes instead of asking unnecessary questions. Check for permissions, but if the path forward is clear, just do it.
- If there is ambiguity, use sensible defaults based on repo conventions.
- If you are unsure about something, ask for clarification, but try to be specific about what you are unsure about and what you think the answer might be.
