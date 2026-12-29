<p align="center">
  <img src="https://visitor-badge.laobi.icu/badge?page_id=TrieuHzang.embedded-linux-orange-pi-zero&left_text=Repo%20Traffic" alt="Repo Traffic">
</p>

<h1 align="center">Embedded Linux Development on Orange Pi Zero</h1>

<p align="center">
  <strong>System Bring-up | BSP Development | Linux Device Drivers | Buildroot</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Orange%20Pi%20Zero-F58025" alt="Orange Pi Zero">
  <img src="https://img.shields.io/badge/Language-C-00599C?logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/OS-Linux-FCC624?logo=linux&logoColor=black" alt="Linux">
  <img src="https://img.shields.io/badge/Architecture-ARMv7-0091BD?logo=arm&logoColor=white" alt="ARM">
  <img src="https://img.shields.io/badge/Build-Buildroot-4CAF50" alt="Buildroot">
</p>

## 1. Introduction

This personal project focuses on embedded Linux development on the **Orange Pi Zero**, powered by the **Allwinner H2+ SoC**.

The project explores the complete embedded Linux development workflow, including bootloader configuration, Linux kernel compilation, root filesystem construction, user-space programming, Linux device driver development, and automated system integration using Buildroot.

The system is built from upstream source code and validated on physical hardware, with an emphasis on understanding the interaction between hardware, kernel space, and user space.

## 2. Hardware Platform

| Component | Specification |
| --- | --- |
| Development board | Orange Pi Zero |
| SoC | Allwinner H2+ |
| Processor | Quad-core ARM Cortex-A7 |
| Architecture | ARMv7-A |
| RAM | 256 MiB |
| Storage | 32 GB microSD card |
| Debug interface | UART |
| Host operating system | Ubuntu Linux |
| Programming language | C |

## 3. System Architecture

```mermaid
flowchart TD
    A[Power On] --> B[BootROM]
    B --> C[SPL]
    C --> D[U-Boot]
    D --> E[Linux Kernel]
    F[Device Tree] --> E
    E --> G[Root File System]
    G --> H[BusyBox Init]
    H --> I[User Space Applications]
    I <-->|System Calls / IOCTL| J[Linux Device Drivers]
    J --- E
    J --> K[Hardware]
```

The boot process initializes the hardware, loads the Linux kernel, mounts the root filesystem, and starts user-space applications.

## 4. Technology Stack

| Component | Technology |
| --- | --- |
| Bootloader | U-Boot |
| Operating system | Embedded Linux |
| Root filesystem | BusyBox, ext4 |
| Build system | Kbuild, Kconfig, Buildroot |
| Cross-compilation | ARM GNU Toolchain |
| Hardware description | Device Tree |
| Device drivers | Linux Kernel Modules |
| Application interface | System Calls, IOCTL |
| Debugging | UART, Picocom, dmesg |
| File transfer | XMODEM |
| Version control | Git, GitHub |

## 5. Key Features

### 5.1. Embedded Linux System Bring-up

- ARM cross-compilation.
- U-Boot and SPL compilation.
- Linux kernel configuration and compilation.
- Kconfig, Kbuild and menuconfig.
- Device Tree configuration.
- BusyBox-based minimal root filesystem.
- SD card partitioning and firmware deployment.
- Automatic boot using Extlinux.
- UART-based system debugging.

### 5.2. Linux Kernel Development

- Loadable Kernel Modules (LKM).
- Kernel module initialization and cleanup.
- Kernel logging using printk.
- Dynamic module insertion and removal.
- Kernel module compilation using Kbuild.

### 5.3. Linux Device Driver Development

- Character device driver registration.
- Dynamic major and minor number allocation.
- Device node creation.
- Linux file_operations interface.
- Implementation of open(), read(), write(), and release().
- Data transfer between user space and kernel space.
- copy_to_user() and copy_from_user().
- Mutex-based synchronization.
- IOCTL command implementation.

### 5.4. User-Space Application Development

- Linux system calls and file descriptors.
- C application cross-compilation.
- Application-to-driver communication.
- Device read/write operations.
- IOCTL-based device control.
- Static and dynamic linking.
- Application deployment and hardware testing.

### 5.5. Buildroot Integration

- Automated cross-toolchain generation.
- U-Boot and Linux kernel integration.
- BusyBox and root filesystem generation.
- Bootable SD card image generation.
- Custom package development using BR2_EXTERNAL.
- Application integration into the target root filesystem.
- Incremental builds and system image generation.

## 6. Application and Driver Communication

```mermaid
flowchart TD
    A[User Space Application] --> B["open(), read(), write(), ioctl()"]
    B --> C[System Call Interface]
    C --> D[Virtual File System]
    D --> E[file_operations]
    E --> F[Character Device Driver]
    F --> G[Kernel Buffer / Device State]
```

User-space applications communicate with kernel drivers through device nodes and system calls.

The driver implements callback functions, manages internal data, and provides an IOCTL interface for device configuration and control.

## 7. Repository Structure

```text
embedded-linux-orange-pi-zero/
├── 02-cross-compile/       # ARM cross-compilation
├── 03-u-boot/              # Bootloader configuration
├── 04-linux-kernel/        # Linux kernel configuration
├── 05-busybox/             # BusyBox and RootFS initialization
├── 06-userspace/           # User-space applications
├── 08-kernel-module/       # Loadable kernel modules
├── 09-char-driver/         # Character device driver
├── 10-char-rw/             # Driver read/write operations
├── 11-driver-app/          # Application-driver communication
├── 12-ioctl/               # IOCTL implementation
├── 13-buildroot/           # Buildroot system integration
│   └── br2-external-orange-pi/
├── .gitignore
└── README.md
```

## 8. System Build and Integration

Two approaches are implemented and evaluated in this project.

| Component | Manual Build | Buildroot |
| --- | --- | --- |
| U-Boot | 2026.10 | 2024.10 |
| Linux Kernel | 6.12.123 | 6.12.3 |
| BusyBox | 1.38.0 | 1.37.0 |
| RootFS | Manual construction | Automated generation |
| Deployment | Individual components | SD card image |
| Hardware boot | Verified | Verified |

### Development Workflow

```mermaid
flowchart LR
    A[Source Code] --> B[Configuration]
    B --> C[Cross Compilation]
    C --> D[System Integration]
    D --> E[Firmware Deployment]
    E --> F[Hardware Testing]
    F --> G[Debugging]
    G --> A
```

## 9. Testing and Results

All major stages of the manually constructed system were validated on the physical Orange Pi Zero board.

### 9.1. User-Space Application

```text
Hello from Orange Pi!
My PID: 109
```

### 9.2. Kernel Module

```text
Hello from Kernel Space!
Goodbye from Kernel Space!
```

### 9.3. Character Device Driver

```text
# echo "Hello from Zang Ha" > /dev/hello
# cat /dev/hello
Hello from Zang Ha
```

### 9.4. IOCTL Application

```text
Current level: 75
Buffer length: 26
After clear: 0 bytes
```

### 9.5. Buildroot System

```text
Welcome to Buildroot for the Orange Pi Zero

OrangePi_Zero login: root

# uname -r
6.12.3
```

| Metric | Observed Result |
| --- | --- |
| Buildroot version | 2025.02.21 |
| SD card image size | 61 MiB |
| RootFS image size | 60 MiB |
| Idle RAM usage | Approximately 14 MiB |
| System boot | Successful |
| Custom application package | Successfully built |

## 10. Development Roadmap

- [x] ARM cross-compilation
- [x] U-Boot and SPL
- [x] Linux kernel configuration
- [x] Device Tree fundamentals
- [x] BusyBox and RootFS
- [x] User-space applications
- [x] Kernel modules
- [x] Character device drivers
- [x] Driver read/write operations
- [x] IOCTL interface
- [x] Buildroot system integration
- [x] Custom Buildroot package development
- [ ] Custom package runtime validation
- [ ] Kernel module integration into Buildroot
- [ ] Platform drivers
- [ ] Device Tree matching
- [ ] GPIO and MMIO
- [ ] Interrupt handling
- [ ] DMA and memory management
- [ ] Linux Media Subsystem and V4L2
- [ ] Embedded Linux porting to other SoC platforms

## 11. References

- [Linux Kernel Documentation](https://docs.kernel.org/)
- [U-Boot Documentation](https://docs.u-boot.org/)
- [Buildroot](https://buildroot.org/)
- [BusyBox](https://busybox.net/)
- [Device Tree Specification](https://www.devicetree.org/)

## Contact & Support

**Trieu Ha Giang** - Embedded Systems Engineering Student

```text
Thank you for visiting this repository.
If you have any questions or feedback about embedded Linux,
BSP development, or Linux device drivers, feel free to reach out.
```

**My contact:**

[![Email](https://img.shields.io/badge/Email-trieuhagiang1312%40gmail.com-EA4335?style=flat&logo=gmail&logoColor=white)](mailto:trieuhagiang1312@gmail.com)
[![GitHub](https://img.shields.io/badge/GitHub-TrieuHzang-181717?style=flat&logo=github&logoColor=white)](https://github.com/TrieuHzang)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-haazangg-0A66C2?style=flat&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/haazangg/)
