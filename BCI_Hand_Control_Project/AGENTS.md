# AGENTS.md

## Project Name

BCI Hand Control Project

## Project Goal

This project aims to build a modular brain-computer interface system for controlling a robotic hand using non-invasive EEG signals.

The full system includes:

1. Robotic hand hardware control
2. Embedded or serial-based hand controller
3. EEG raw data acquisition
4. EEG preprocessing
5. EEG feature extraction
6. EEG decoding
7. Control mapping and safety strategy
8. Upper-computer UI
9. System integration and testing

## Development Principle

Do not implement the whole system at once.

Always develop the project module by module.

Each task must be:

- small
- testable
- modular
- documented
- compatible with later integration

## Preferred Language

Use Python for upper-computer software, EEG processing, decoding, UI, and simulation.

Use C/C++ only for embedded firmware when necessary.

## Python Requirements

Prefer clean, readable Python code.

Use type hints where reasonable.

Use modular design.

Avoid hard-coded paths.

All important parameters should be configurable.

## Initial Technical Stack

- Python 3.10+
- numpy
- scipy
- mne
- scikit-learn
- pyserial
- PySide6 or PyQt6
- matplotlib
- torch, only when deep learning is needed

## Coding Rules

- Do not mix EEG acquisition, decoding, UI, and hand control in one file.
- Use separate modules for acquisition, preprocessing, decoding, control mapping, and UI.
- Add clear docstrings.
- Add minimal unit tests for every new core module.
- When hardware is not available, implement a simulator or mock interface.
- Do not delete existing files unless explicitly asked.
- Before changing architecture, explain the reason.

## Robotic Hand Control Rules

The robotic hand should be controlled through a standard command interface.

Example commands:

- OPEN_HAND
- CLOSE_HAND
- PINCH
- STOP
- RESET
- MOVE_FINGER

All commands must pass through a safety layer before being sent to hardware.

## EEG Processing Rules

The EEG pipeline should support:

- raw data input
- channel selection
- bandpass filtering
- notch filtering
- epoch segmentation
- feature extraction
- online sliding-window inference

For SSVEP, the first target pipeline should support FFT, CCA, and FBCCA.

For motor imagery, the first target pipeline should support CSP + LDA/SVM.

## UI Rules

The upper-computer UI should include:

1. EEG connection status
2. EEG waveform display
3. decoding result display
4. robotic hand status display
5. manual control panel
6. data logging panel
7. emergency stop button

## Testing Rules

Every core module should have at least one simple test.

Use mock EEG data and mock robotic hand interfaces when real hardware is unavailable.

## Output Requirement

For every task, provide:

1. changed files
2. design explanation
3. how to run
4. how to test
5. next recommended task
