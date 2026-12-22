# Project Title

## Project Description
The firmware is used with SmartKarshak Board. For reference, find <URL>. The Smart Karshak Box utilizes an A9 lightweight GSM/GPRS module to control a 3-phase motor starter. This board allows connection to the motor starter and enables remote control via IVRS, SMS, or a dedicated application. The board communicates with an MQTT server, and the corresponding app connects to this server to control the board.

## High Lights: Play audio directly to the Caller on Ai-thinker A9G module
* Original firmware and CSDK do not support MIC overriding during call.
* This implementation allows playing audio to the caller by directly overriding MIC buffers.
* IVRS data is stored as 4-bit 4 Khz from normal voice records and is held in on-module memory.
* The module natively supports 8kHz 16-bit resolution, but audio data is converted on the fly from 4-bit 4KHz, which conserves on-module memory for normal voice recording.
* The IVRS menu can be easily configured.
* Audio data is converted into a loader file and can be loaded along with the firmware.
* Necessary scripts to convert audio into compressed 4-bit format are available.
* Any language can be implemented by simply changing the macro during the build process.

## Usage
The firmware is part of the [GPRS_C_SDK](https://github.com/Ai-Thinker-Open/GPRS_C_SDK). The original repository is located at [here](https://github.com/MasterSwords1/GPRS_C_SDK). Check the original repo for setup and installation details. To use the software:
* Copy the entire repository into the demo folder.
* Copy the launch.bat file into the GPRS_C_SDK main folder and run it.

## Author
Raghavendra Prasad G.V.

