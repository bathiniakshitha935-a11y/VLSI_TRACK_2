# Day 1 – RISC-V Architecture and Fundamentals

## 1. Introduction

RISC-V is an open, modular instruction set architecture (ISA). An ISA defines the instructions that software can use to communicate with a processor. RISC-V is used in education, research, embedded systems and processor development because its base instruction set is simple and can be extended with standard instruction extensions.

This session introduces the relationship between C programs, assembly instructions and processor execution. It also introduces the RISC-V register set, integer data representation and the basic software toolchain.

## 2. Learning objectives

By the end of this session, I should be able to:

- Explain the difference between an ISA and a processor implementation.
- Describe the basic C-to-machine-code flow.
- Identify the general-purpose registers in RV64I.
- Recognise common RV64I and RV64M instruction groups.
- Explain signed, unsigned and two's-complement representation.
- Compile a simple program for a RISC-V target and inspect its assembly.
- Describe the role of a RISC-V simulator such as Spike.

## 3. RISC-V architecture

RISC-V is an instruction set architecture, not a particular processor chip. Different processor designs can implement the same RISC-V ISA.

### 3.1 ISA and microarchitecture

- **ISA:** The programmer-visible specification, including instructions, registers, data types and memory behaviour.
- **Microarchitecture:** The internal design used to implement the ISA, such as the pipeline, control logic, caches and execution units.
- **Processor implementation:** The actual hardware design that implements an ISA.

### 3.2 RV32 and RV64

The number in RV32 or RV64 indicates the width of the integer registers and the native integer address calculations:

- **RV32:** 32-bit integer registers.
- **RV64:** 64-bit integer registers.

RV64 is commonly used in this workshop's examples. The standard base integer instruction set for RV64 is RV64I.

## 4. Software-to-hardware flow

A C program is translated through several stages before a processor executes it:

1. **C source:** The programmer writes a high-level program.
2. **Compiler:** The compiler translates C into assembly instructions for the target architecture.
3. **Assembler:** Assembly instructions are encoded as machine instructions.
4. **Linker:** Object files and required libraries are combined into an executable.
5. **Execution:** A compatible RISC-V processor or simulator executes the program.

A typical toolchain may include:

| Tool | Purpose |
|---|---|
| GCC | Compiles C source code |
| RISC-V cross-compiler | Generates code for a RISC-V target |
| Assembler | Converts assembly into machine code |
| Linker | Combines object files and libraries |
| `objdump` | Displays disassembly and object-file information |
| Spike | Instruction-set simulator for RISC-V |

## 5. RISC-V instruction-set extensions

RISC-V uses a modular ISA. A base instruction set can be combined with standard extensions.

- **I – Integer base:** Basic integer arithmetic, logical operations, loads, stores and control-flow instructions.
- **M – Multiply/divide:** Integer multiplication and division instructions.
- **A – Atomic:** Atomic memory operations.
- **F and D – Floating point:** Single-precision and double-precision floating-point instructions.
- **C – Compressed:** Shorter instruction encodings for selected operations.

For this introductory session, RV64I and RV64M are useful instruction-set groups to recognise. The exact extensions available depend on the processor or simulator configuration.

## 6. General-purpose registers in RV64I

RV64I provides 32 integer registers, named `x0` through `x31`. Each register is 64 bits wide.

| Register | ABI name | Common role |
|---|---|---|
| x0 | zero | Always reads as zero |
| x1 | ra | Return address |
| x2 | sp | Stack pointer |
| x3 | gp | Global pointer |
| x4 | tp | Thread pointer |
| x5–x7 | t0–t2 | Temporary registers |
| x8–x9 | s0–s1 | Saved registers; x8 may also be called `fp` |
| x10–x17 | a0–a7 | Argument and return-value registers |
| x18–x27 | s2–s11 | Saved registers |
| x28–x31 | t3–t6 | Temporary registers |

Important points:

- `x0` is hardwired to zero; writing to it does not change its value.
- `sp` (`x2`) points to the current stack location.
- `ra` (`x1`) holds a return address for common function-call sequences.
- `a0`–`a7` are used for function arguments; `a0` and `a1` can also carry return values.
- ABI names make assembly easier to read than numeric register names.

## 7. Basic instruction examples

The following are examples of common RISC-V assembly instructions:

```asm
addi t0, zero, 10     # t0 = 10
addi t1, zero, 20     # t1 = 20
add  t2, t0, t1       # t2 = t0 + t1
sub  t3, t1, t0       # t3 = t1 - t0
and  t4, t0, t1       # bitwise AND
or   t5, t0, t1       # bitwise OR
```

These examples illustrate the syntax. The assembler accepts ABI register names such as `t0` and `a0`.

### 7.1 Pseudo-instructions

Some assembly statements are assembler conveniences rather than distinct base machine instructions. Examples include:

- `li rd, imm` – load an immediate value.
- `mv rd, rs` – copy a register value.
- `nop` – do no useful operation.
- `ret` – return from a function.

The assembler expands pseudo-instructions into one or more real instructions as required.

## 8. Number representation

Computers store values as bits. The same bit pattern can represent different values depending on whether it is interpreted as signed or unsigned.

### 8.1 Unsigned integers

For an unsigned 64-bit value, the range is:

\[
0 \text{ to } 2^{64}-1
\]

### 8.2 Signed integers

For a signed 64-bit two's-complement value, the range is:

\[
-2^{63} \text{ to } 2^{63}-1
\]

### 8.3 Two's complement

Two's complement is the common representation used for signed integers. To form the negative of a positive binary value:

1. Invert every bit.
2. Add one to the result.

In C, use fixed-width types and the matching format macros when exact widths are required. For example, `uint64_t` and `UINT64_MAX` are defined in `<stdint.h>` on platforms that provide the type. Avoid calculating the maximum 64-bit integer with floating-point `pow()`, because floating-point values cannot represent every 64-bit integer exactly.

## 9. Stack and memory basics

The stack is a memory region commonly used for function-call information, local variables and saved register values.

- The stack pointer is register `sp` (`x2`).
- On the standard RISC-V ABI, the stack grows toward lower memory addresses.
- A function may reserve stack space by adjusting `sp`.
- A function that needs to preserve saved registers or its return address may store them in its stack frame.

The exact stack-frame layout depends on the function and compiler.

## 10. Practical experiment – sum of integers from 1 to 100

### Aim

Write a C program that calculates the sum of integers from 1 through 100, compile it, run it and inspect the generated RISC-V assembly.

### C program

Save as `sum_1_to_100.c`:

```c
#include <stdio.h>

int main(void)
{
    unsigned int sum = 0;

    for (unsigned int i = 1; i <= 100; ++i) {
        sum += i;
    }

    printf("Sum from 1 to 100 = %u\n", sum);
    return 0;
}
```

### Expected result

```text
Sum from 1 to 100 = 5050
```

### Native compilation (on a Linux host with GCC)

```bash
gcc -Wall -Wextra -O0 sum_1_to_100.c -o sum_native
./sum_native
```

### Cross-compilation and simulation

The following example assumes a Linux-targeting RISC-V toolchain and the Spike proxy kernel (`pk`) are installed:

```bash
riscv64-linux-gnu-gcc -Wall -Wextra -O0 \
  -march=rv64gc -mabi=lp64d \
  sum_1_to_100.c -o sum_riscv.elf

spike pk sum_riscv.elf
```

Toolchain names and supported ISA/ABI options can differ by installation. Check the compiler's target configuration and your lab instructions before using these commands. A bare-metal `riscv64-unknown-elf-gcc` toolchain uses a different startup and linking flow; it does not automatically produce a Linux executable that can be run with `spike pk`.

### Inspect the assembly

```bash
riscv64-linux-gnu-objdump -d sum_riscv.elf
```

Look for instructions that load values, update the loop counter, add values and branch back to the loop. The exact register allocation and instruction sequence depend on compiler version and optimisation settings.

## 11. Practical checklist

- [ ] Compile and run the program with native GCC.
- [ ] Cross-compile it for the RISC-V target used in the lab.
- [ ] Run it in Spike using the correct runtime environment.
- [ ] Inspect the disassembly with `objdump`.
- [ ] Capture screenshots of commands and actual outputs.
- [ ] Record the toolchain version and any errors encountered.

## 12. Observations

Complete this section after performing the experiment:

- Native GCC output:
- RISC-V compiler version:
- Target architecture and ABI options:
- Spike version and run command:
- Result observed:
- Assembly instructions noticed:
- Errors and how they were resolved:

## 13. Conclusion

In this session, I studied the RISC-V ISA, the RV64 register set, instruction extensions, integer representation and the software compilation flow. The practical exercise connects a simple C program to its RISC-V executable and assembly listing. The next step is to understand how functions exchange arguments and return values using the RISC-V ABI.

