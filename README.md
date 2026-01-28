# Digital Image Processing Project (UDP)

## 0. Build the Project

To compile the project and library:

1. Open your terminal.
2. Go to the `project` directory:
   ```bash
   cd project
   ```
3. Run `make` (or `make clean` first to ensure a fresh build):
   ```bash
   make clean
   make
   ```

This will create the `iptool` executable in `project/bin`.

## 1. Run the Project

1. Navigate to the `bin` directory:
   ```bash
   cd bin
   ```
2. Run the tool with a parameter file:
   ```bash
   ./iptool parameters.txt
   ```

## 2. Parameter File Format

The parameter file (e.g., `parameters.txt`) lists the operations to perform. Each line represents one operation:

```text
InputImage OutputImage FunctionName [Parameter1] [Parameter2] ...
```

**Example:**
```text
baboon.pgm output.pgm add 50
baboon.pgm baboon_dark.pgm decreaseB 128 50
```

### Supported Functions

| Function Name | Parameters | Description |
| :--- | :--- | :--- |
| **`decreaseB`** | `threshold` (int), `value` (int) | Subtracts `value` from pixels < `threshold`. |

---
**Note:** This project supports `.pgm` (gray-level) and `.ppm` (color) formats.
