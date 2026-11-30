<div align="center">

# 🦾 Brazo Robótico 4-DOF — ROS 2 & ESP32

**Sistema de control robótico distribuido de 4 grados de libertad desarrollado para el semillero IEEE RAS Javeriana**

[![ROS 2](https://img.shields.io/badge/ROS_2-Jazzy-22314E?style=for-the-badge&logo=ros&logoColor=white)](https://docs.ros.org/en/jazzy/)
[![ESP32](https://img.shields.io/badge/ESP32-PlatformIO-E7352C?style=for-the-badge&logo=espressif&logoColor=white)](https://platformio.org/)
[![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![Python](https://img.shields.io/badge/Nodos-Python_3.12-3776AB?style=for-the-badge&logo=python&logoColor=white)](https://www.python.org/)
[![Ubuntu](https://img.shields.io/badge/OS-Ubuntu_24.04-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)](https://ubuntu.com/)
[![IEEE RAS](https://img.shields.io/badge/IEEE_RAS-Pontificia_Universidad_Javeriana-00629B?style=for-the-badge&logo=ieee&logoColor=white)](#)

</div>

---

## 📋 Descripción General

Este proyecto integra el control cinemático y operativo de un **brazo manipulador de 4 grados de libertad (4-DOF)** con pinza (*gripper*), combinando el procesamiento de alto nivel en **ROS 2 Jazzy** con la generación precisa de señales PWM por hardware en un microcontrolador **ESP32**.

El diseño separa la lógica de usuario y planeación de movimientos de la actuación física mediante comunicación serial UART a `115200 baudios`, permitiendo controlar cada articulación de forma individual o ejecutar secuencias automatizadas como *Home* y *Pick & Place*.

---

## 🏗️ Arquitectura del Sistema

```text
┌───────────────────────────┐       ROS 2 Topics / Services       ┌───────────────────────────┐
│     Nodo: control_brazo   │ ──────────────────────────────────► │    Nodo: serial_bridge    │
│   (Interfaz CLI Python)   │   /brazo/angulos (Int32MultiArray)  │   (Puente UART Python)    │
└───────────────────────────┘   /brazo/home      (Trigger)        └─────────────┬─────────────┘
                                /brazo/pick_and_place (Trigger)                 │
                                                                                │ Serial USB
                                                                                │ 115200 bps
                                                                                ▼
                                                                  ┌───────────────────────────┐
                                                                  │      Firmware ESP32       │
                                                                  │   Clase BrazoRobotico     │
                                                                  │  (4x PWM Timers @ 50 Hz)  │
                                                                  └─────────────┬─────────────┘
                                                                                │
                                                           ┌──────────┬─────────┴─┬──────────┐
                                                           ▼          ▼           ▼          ▼
                                                        [Base]    [Hombro]     [Codo]     [Pinza]
