# BCI Hand Control Project

This project is a modular brain-computer interface system for controlling a
robotic hand with non-invasive EEG signals.

The repository is currently an extensible Python project skeleton. It does not
connect to real EEG hardware or a real robotic hand yet, and it does not contain
complex decoding algorithms.

## Project Goal

The long-term goal is to integrate these parts step by step:

- EEG acquisition
- EEG preprocessing and feature extraction
- EEG decoding
- Control mapping and safety checks
- Robotic hand command transport
- Upper-computer UI
- System integration and testing

## Directory Structure

```text
BCI_Hand_Control_Project/
├── config/
│   └── default_config.yaml
├── eeg_acquisition/
│   └── __init__.py
├── eeg_processing/
│   └── __init__.py
├── eeg_decoding/
│   └── __init__.py
├── hand_controller/
│   ├── __init__.py
│   ├── commands.py
│   ├── interface.py
│   ├── mock_controller.py
│   ├── safety.py
│   ├── README.md
│   ├── Hardware/
│   └── Software/
├── control_mapping/
│   └── __init__.py
├── upper_computer_ui/
│   └── __init__.py
├── tests/
│   ├── __init__.py
│   └── test_hand_controller.py
├── AGENTS.md
└── README.md
```

## Configuration

The default configuration lives in `config/default_config.yaml`.

It currently contains:

- EEG sampling rate
- EEG channel count
- Online sliding-window length
- Control command cooldown time
- Robotic hand serial parameters
- Mock mode for avoiding real hardware access

## How To Run

There is no application entry point yet. For now, verify that the package
skeleton can be imported:

```bash
python -c "import eeg_acquisition, eeg_processing, eeg_decoding, hand_controller, control_mapping, upper_computer_ui; print('Project skeleton is ready')"
```

## How To Test

Run the current unit tests with the standard library test runner:

```bash
python -m unittest
```
