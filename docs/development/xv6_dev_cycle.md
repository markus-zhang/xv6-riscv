## xv6 development cycle:

version 2026-12-14: initial commit from discussion with ChatGPT

### 1. Task identification
I should encode the following dimensions into the task number:
- Task type: Feature (feature/), bug fix (fix/), refactoring (refactor/), testing (test/), documentation (doc/), etc.
- Task origin: User space (user/) or kernel space (kernel/).
- Sequence number: A unique identifier. (Not sure how to automatically assign one)

I should NOT encode the phase, subsystem, priority or complexity into the identifier. Those are better maintained as separate attributes, as they might change during development. The task number should remain permanent.


### 2. Task analysis
This is the most important part of the procedure, as it develops systems engineering skills rather than simply produce working software.

The analysis has four stages:

1. Research	Study 
	I should read existing implementations, manuals and historical design decisions. For example, how did Unix System V implement the feature? How did the feature evolve in Linux throughout the years? I sohuld consult the following sources:

	- Documentation (e.g. the man page): What the program promises to do.
	- Source code: What the implementation actually does.
	- Experimentation: How the program behaves under particular circumstances, including undocumented edge cases.

2. Specification	
	Define the externally observable behaviour of the implementation. The first stage usually does not require a full set of functionalities. I should break them down into different stages/phases, but each one should involve a change in the specification documentation.

3. Objectives	
	Identify the technical requirements necessary to satisfy the specification. How can the user invoke the feature? If fixing the bug requires modifications in the kernel space, what are they? Objectives should be clearly defined, immediately actionable items.

4. Non-objectives	
	Explicitly define what will NOT be implemented in this task.


I should complete the Specification stage before moving onto the implementation stage.


### 3. Testing

Each ticket should define a set of tests that the changes must go through to prove their correctness. Each test should have a defined initial condition, input, expected output and expected system state afterward.

*Note to self: Please develop an automated testing system as soon as possible*

There should eventually be two levels of testing:
- Task-specific tests: Verify that the implementation satisfies its specification.
- Regression tests: Verify that the existing system continues to function correctly.

Over time, I should accumulate a permanent, reusable test suite rather than a collection of disposable experiments. Every subsequent change should go through the full test suite.

### 4. Documentation and handwritten notes

Each task should involve a creation or modification of online documentation (e.g. `.md` files in the repo), as well as some handwritten notes in the kernel engineer notebook.

The online documentation serves the **users** and **future developers** of the xv6 kernel/operating system, while the notebook contains explanations and memories of my development.

### 5. Task closure
Every task should have a formal completion criterion.

A task should only be considered closed when:
- All specified objectives are satisfied.
- All required tests pass.
- Existing regression tests pass.
- Documentation is updated.
- Changes are checked into version control.
- Outstanding issues are recorded separately.

This also prevents scope creep, since newly discovered problems can become independently numbered tasks instead of indefinitely extending the current one.

### 6. Task management

Development should be trunck-based. Everyone creates feature branches from `main`, and merge back into it. Each task originates from a GitHub issue, with the following format:

`<ORIGIN>-<TYPE>[-<TYPE>-]<GITHUB_ISSUE_NUMBER>` 

- Issue number is managed by GitHub itself
- The second `TYPE` is optional. It is used to further clarify the ticket.

Origin 	user		User space
Origin	kernel		Kernel space
Origin	sys			System-wide (build system, toolchain, etc.)
Type	feat		Feature
Type	fix			Bug fix
Type	refactor	Refactoring
Type	test		Testing
Type	doc			Documentation
Type	main		Maintenance

For example, this is a valid issue title: `[sys-feat-doc] Add development cycle documentation`. And the corresponding feature branch: `sys/feat/doc/6-development_cycle` -- GitHub assigned #6 to this issue.