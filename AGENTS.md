# Agent instructions

## Rules of execution
- Never run git commands yourself unless they're read-only.
- For rules of execution follow [Claude.md](Docs/workflows/claude.md).
- When writing widgets follow [Clean Monolith.md](Docs/workflows/clean_monolith.md).
- When writing business logic follow [Class Refactor.md](Docs/workflows/class_refactor.md).

Read and follow the [Contributing guidelines](CONTRIBUTING.md) in full before making any changes. Make sure nothing is set as the default in the system and only I will do that after testing is complete.

## Bug tracker
Whenever a bug or missing feature is mentioned by the user or discovered while working, add it to [BUG TRACKER.md](BUG%20TRACKER.md) right away, before or alongside any fix, following the rules at the top of that file. When its status changes (fixed, workaround, not a bug), update that row instead of adding a new one, and name the test that covers it. The tracker is the checklist for retesting the app if it ever moves to another language or toolkit.

## Grill the Plan
Whenever the prompt instructs you to "Grill the plan", you are supposed to Grill the plan for 3 rounds:
Find gaps, discrepancies, inconsistencies, contradictions and disparities and oversights in the plan, then harden the current plan against it and then give me a prompt to start the implementation in the new chat. Define the success criteria as well since the cheaper model will not be able to do so.

## Update version
On every git commit.