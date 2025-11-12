# MemBox
A library for patching memory

## Usage

### Using the Process class

**Initializing / attaching to a process:**
```c++
using namespace MemBox;

// Attach to a process using either an procid or processname
std::expected<Process, MemboxException> proc = Process::Attach(PROCESS_ALL_ACCESS, 14567);
// Or
std::expected<Process, MemboxException> proc = Process::Attach(PROCESS_ALL_ACCESS, L"MyProgram.exe");

if (!proc)
{
    std::println("Could not attach process, {}", proc.error().what());
    return 0;
}
```

**Getting the module base address:**
```c++
std::expected<Process, MemboxException> proc = Process::Attach(PROCESS_ALL_ACCESS, 14567);
Process &process = proc.value();

// Get the module base address
const uintptr_t modAddr = process.GetModuleBaseAddress(L"Example.dll");
```

### Using the ProcessMemory class

**Reading from memory:**
```c++
// Init class
ProcessMemory memory(process);

// Read a T value, in this case int
if (auto result = memory.Read<int>(modAddr + 0x123456); result)
{
	int value = result.value();
}
else
{
    std::println("Could not read address, returned error code: {}", result.error());
}
```

Or if you also want to retrieve the number of bytes read:
```c++
int outVal;
if (auto result = memory.Read(modAddr + 0x2DB, outVal); result)
{
    size_t bytesRead = result.value();
	std::println("Read {} bytes, value: {}", bytesRead, outVal);
}
```

Alternatively read to a buffer:
```c++
std::array<char, 16> buffer;
if (auto result = memory.Read(modAddr + 0x123456, buffer.data(), buffer.size()); result)
{
    const size_t bytesRead = result.value();
    // do something with filled buffer array...
}
```

**Writing to a memory address:**
```c++
ProcessMemory memory(process);

double value = 4.2;
if (auto result = memory.Write(modAddr + 0x1234, value); !result)
{
	std::println("Failed to write data {}", result.error());
    return 0;
}
```
Alternatively write from a buffer:
```c++
std::array<char, 4> arr = { 0x16, 0x90, 0x90, 0xF0 };
if (auto result = memory.Write(modAddr + 0x1234, arr.data(), arr.size()); !result)
{
    std::println("Failed to write data {}", result.error());
    return 0;
}
```

It is also possible to write a NOP instruction using:
```c++
ProcessMemory memory(process);

const size_t nopSize = 10;
memory.WriteNOPInstruction(modAddr + 0x1234, nopSize);
```

**Finding a dynamic address:**
```c++
ProcessMemory memory(process);

std::vector<uint> offsets = { 0x158, 0x3A8 };
if (auto result = memory.FindDynamicAddress(modAddr + 0x7DC0AF0, offsets); result)
{
	uintptr_t dynamicAddr = result.value();
    // Do something with the dynamic address...
}
```

## Libraries used
* [utf8cpp](https://github.com/nemtrif/utfcpp)
