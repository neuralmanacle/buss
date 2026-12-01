# Target architecture

Buss separates control-plane policy and IPC from deadline-sensitive PCM processing. Only the core and CLI are currently implemented.

```mermaid
flowchart TD
    A[Client SDK and CLI] --> B[Audio service and IPC]
    B --> C[Policy and zone routing]
    V[Vehicle events] --> C
    C --> D[Real-time engine]
    N[Network audio] --> D
    D --> E[DSP and native C kernels]
    E --> F[Platform abstraction]
    F --> G[Linux ALSA]
    F --> H[Android audio integration]
    F --> I[Virtual devices]
    E --> J[Optional audio inference]
```

Core and DSP must remain independent of OS APIs. Platform adapters own device resources. Control messages cross bounded queues; blocking I/O, allocation and logging stay outside the real-time callback. Native C interfaces use explicit buffer lengths, ownership and error codes. Automotive integration is experimental, not OEM-certified. Bluetooth, RTOS and I2S remain optional hardware extensions.
