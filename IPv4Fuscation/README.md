# IPv4 Obfuscation

This was a pretty cool technique to obfuscate raw bytes as IP addresses, de-obfuscate them at runtime and then execute them. In this repo you can find the following.

- `IPv4Fuscator.c` - This will convert raw bytes to a `char*` array ready to be placed into shellcode runners.
- `IPv4Executor.c` - This is a basic PoC of a shellcode runner that will de-obfuscate the char array and then load it into its current process.

> NOTE: The shellcode found in this repo is not actual executable code, you will have to generate your own :)

 ## IPv4Fuscator explained

This program contains 4 main helper function which are listed below. Not all of these functions are specifically for IPv4Fuscation.

- `PadData`         - This function pads the given shell code to the nearest multiple of 4. This means no matter what size the shellcode entered is you will always end up with a full IP address at the end.
- `GenerateIPv4`    - This function loops though the the newly padded buffer, converts each byte to decimal and outputs it in a Copy/Paste array ready to be loaded.
- `DeobfuscateIPv4` - This is the main de-obfuscation function which will be implemented into any shellcode runner and used to convert the IP address array back into raw bytes before execution. 
- `PrintHex`        - This function isn't involved in the obfuscation of the shellcode, this function is used to print the raw hex value of the of the hard coded array after de-obfuscation.

## IPv4Executor Explained

This is a very basic shellcode runner to prove concept that the ip address array, once converted back to raw bytes does infact execute.
This implements the use of `VirtualAlloc`, `VirtualProtect`, `memcpy` and `CreateThread` along with the `Deobfuscation` function to allocate memory, 
move the payload into that address space and then execute it.

## Editions to add

`MACFuscator` and `IPv6Fuscator`, The idea is completely the same and if anything its actually easier because there is no data conversion as IPv6 and MAC addresses are already represented in hex.

## Disclaimer
> ⚠️ **For educational and authorized testing only.** Use solely on systems you
> own or have explicit permission to test. The author is not responsible for any
> misuse or damage. Use at your own risk.
