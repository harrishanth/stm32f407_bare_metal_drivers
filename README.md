Hardware and Development Environment

- Microcontroller: STM32F407VGTx
- Architecture: ARM Cortex-M4
- Programming Language: Embedded C
- IDE: STM32CubeIDE
- Hardware Access: Direct memory-mapped register manipulation
- Register Definitions: Custom peripheral register structures
- Peripheral Abstraction: Custom register-level drivers

Design Approach

- Register-Level Programming: Direct access to memory-mapped peripheral registers.
- Custom Register Definitions: Peripheral registers are represented using custom C structures mapped to their corresponding hardware addresses.
- Modular Architecture: GPIO, I2C, SPI and USART drivers are separated into individual source and header files.
- Hardware Abstraction: Custom driver APIs provide an interface between application code and peripheral hardware.
- Reusability: Drivers are organized for integration into STM32F407VGTx applications.