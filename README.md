<div align="center">
  <img src="./MagSart_Logo.png" alt="MagSart logo" width="220">

  <h1>MagSart</h1>

  <p>
    <strong>A lightweight communication protocol built on top of USART</strong>
  </p>

  <p>
    Header-only C library for embedded systems and PC applications.
  </p>

  <p>
    <a href="./MagSart.pdf"><strong>Documentation (PDF)</strong></a>
    &nbsp;·&nbsp;
    <a href="#video-tutorial"><strong>Video Tutorial</strong></a>
  </p>

  <sub>Protocol version 1.0 &nbsp;·&nbsp; Library version 1.0</sub>
</div>

---

## Overview

MagSart simplifies communication between devices connected to a shared
USART bus by enabling automatic sharing and synchronization of variables.

MagSart provides built-in network traffic management, coordinating data 
exchange between devices and preventing simultaneous transmissions. 
This extends the functionality of the USART interface, 
enabling multiple devices to operate on a shared communication bus.

Variables are made available on the network through a simple linking mechanism. 
Once a variable is linked, MagSart automatically manages its synchronization 
between devices, eliminating the need for the application to manually construct
or process communication frames.

The library separates communication logic from hardware-specific
operations, making it suitable for different microcontrollers
and PC applications.

## Key Features

- Single-master, multi-slave architecture
- Automatic device discovery and node recognition
- Automatic variable synchronization
- Non-blocking operation and hot-plug support
- Connection monitoring and broadcast communication
- Lightweight, hardware-independent, single-header library

## Applications

- Communication between microcontrollers
- Multi-device networks over a shared USART bus
- PC-to-microcontroller communication via a single COM port
- Distributed embedded systems
- Data acquisition and monitoring systems

## Video Tutorial

A video tutorial introducing MagSart is currently in preparation.

<!--
[Watch the tutorial on YouTube](https://www.youtube.com/watch?v=VIDEO_ID)
-->

---

<div align="center">
  <sub>Open-source software distributed under the <a href="./LICENSE">zlib/libpng license</a>.</sub>
</div>
