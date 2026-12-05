# AGENTS.md — N.E.R.D. 2 Temperature Node ESP32 Ethernet/PoE

## Project overview

This repository contains the ESP32-S3 Temperature Node
project for the N.E.R.D. 2 Advanced Watermakers Controller.

Developed by CobrAm GmbH / BlueGold Watermakers.

Hardware:
- ESP32-S3
- W5500 SPI Ethernet interface
- Ethernet/PoE node hardware
- ESP-IDF 5.5.4

The node communicates with the N.E.R.D. 2 ESP32-P4
controller through Ethernet.

## Current development status

IMPORTANT: This project is currently a development template,
not a completed temperature measurement firmware.

The existing sensor implementation is a dummy module:
- main/sensors/sensor_dummy.c
- main/sensors/sensor_dummy.h

Do not claim that real temperature acquisition is
implemented or hardware-validated.

The five DS18B20 sensors currently used in N.E.R.D. 2
are managed by the separate Sensor Node at 192.168.0.81.

Do not add sensor drivers or change functionality
unless explicitly requested.

## Network configuration

Current static IP: 192.168.0.83

Current MAC: 02:23:45:67:89:83

Preserve:
- W5500 GPIO assignments
- SPI configuration
- Static IP and MAC
- Ethernet initialization
- Existing HTTP API and JSON formats
- SENSOR_UPDATE_INTERVAL_MS = 1000

Do not introduce RS485 or Modbus communication
unless explicitly requested.

## Source structure

- main/sensor_template.c
- main/sensor_config.h
- main/sensors/sensor_dummy.c
- main/sensors/sensor_dummy.h

The firmware is derived from the N.E.R.D. S3 Sensor
Template architecture.

Preserve compatibility with the existing template
unless modifications are explicitly requested.

## Safety and reliability

This node is intended for marine watermaker monitoring.

Do not invent temperature readings or replace invalid
sensor data with plausible values.

Do not modify network protocols, calibration parameters,
or hardware configurations without authorization.

Do not flash devices or operate connected equipment
without explicit user approval.

## Development workflow

Before making changes:
1. Inspect relevant source files.
2. Explain the intended modification.
3. Identify affected components and interfaces.
4. Preserve existing behavior where possible.
5. Apply minimal, reversible changes.

After making changes:
1. Review the Git diff.
2. Build using ESP-IDF 5.5.4.
3. Report build results and warnings.
4. Verify network/API compatibility.
5. Require hardware testing before release.

Do not claim that a build or hardware test has passed
unless it has actually been performed.

## Git and documentation

- Preserve the imported baseline.
- Use clear and descriptive commits.
- Do not rewrite repository history.
- Do not publish without explicit approval.
- Do not archive or delete other repositories automatically.
- Keep documentation consistent with verified behavior.

The repository is initially PRIVATE.
