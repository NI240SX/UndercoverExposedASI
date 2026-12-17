#pragma once
#include <cstdint>

namespace utils
{
	/**
	 * Replace existing code data with new one
	 *
	 * @param  address:		the address to edit
	 * @param  value:		the value to inject
	 *
	 * @return the previous value
	 */
	template <typename t> t set(std::uint32_t address, t value)
	{
		DWORD old;
		t oldValue;
		auto size = sizeof(value);
		VirtualProtect((LPVOID)address, size, PAGE_EXECUTE_READWRITE, &old);
		oldValue = *reinterpret_cast<t*>(address);
		*reinterpret_cast<t*>(address) = value;
		VirtualProtect((LPVOID)address, size, old, &old);

		return oldValue;
	}

	/**
	 * Make a jump from existing code to a function
	 *
	 * @param  address:		the address to jump from
	 * @param  function:	the function to jump to
	 *
	 * @return the previously called function
	 */
	template <typename t> t jump(std::uint32_t address, t function)
	{
		set<std::uint8_t>(address, 0xE9);
		return (t)(set<std::uint32_t>(address + 1, std::uint32_t(function) - address - 5) + address + 5);
		// value +address +5 = std::uint32_t(function)
	}

	/**
	 * Make a call from existing code to a function
	 *
	 * @param  address:		the address to call from
	 * @param  function:	the function to call
	 *
	 * @return the previously called function
	 */
	template <typename t> t call(std::uint32_t address, t function)
	{
		set<std::uint8_t>(address, 0xE8);
		return (t)(set<std::uint32_t>(address + 1, std::uint32_t(function) - address - 5) + address + 5);
		//		set<std::uint32_t>(address + 1, std::uint32_t(function) - address - 5);
	}

	/**
	 * Fill with NOPs
	 *
	 * @param  address:		the address to start filling from
	 * @param  length:		the number of bytes to NOP
	 */
	void nop(std::uint32_t address, uint32_t length) {
		for (uint32_t i = 0; i < length; i++) {
			set<unsigned char>(address + i, 0x90);
		}
	}

	/**
	 * Set a function address in code
	 *
	 * @param  address:		the address to set
	 * @param  function:	the function to be set
	 *
	 * @return the previously called function
	 */
	//template <typename t> void setFun(std::uint32_t address, t function)
	//{
	//	set<std::uint32_t>(address, std::uint32_t(function));
	//}

	template <typename t> t get(std::uint32_t address) {
		DWORD old;
		auto size = sizeof(t);
		VirtualProtect((LPVOID)address, size, PAGE_EXECUTE_READWRITE, &old);
		t ret = *reinterpret_cast<t*>(address);
		VirtualProtect((LPVOID)address, size, old, &old);
		return ret;
	}





	//SCANNER FOR INJECTION ON ANY EXE
	//seems to work just fine and i don't know how given that i made it myself


	unsigned int scanRange(unsigned int startAddress, unsigned int endAddress, unsigned int numBytes, int* pBytes) {

		//unsigned int ret = 0;

		if (numBytes <= 4) return 0;
		if (pBytes[0] & 0xffffff00) return 0; // check if the first byte is a valid byte value (0-255)


		//		int* pBytes = &bytes;
		unsigned int address = startAddress;
		unsigned int match = 0;

#if defined(_DEBUG) || defined(DEBUG)
		//printf("Scanning for pattern ");
		//for (unsigned int i = 0; i < numBytes; i++) {
		//	if (!(pBytes[i] & 0xffffff00)) printf(" %02X", pBytes[i]);
		//	else printf(" ..");
		//}
		//printf(" between %08X and %08X\n", startAddress, endAddress);
#endif


		while (address < endAddress) {
			if (!match && pBytes[0] == *((unsigned char*)address)) {
				match = 1;
			}
			else if (match) {
				if ((pBytes[match] & 0xffffff00) || (pBytes[match] == *((unsigned char*)address))) {
					//if (match > 2) printf("match %d at address : %08X\n", match, address);
					match++;
					if (match == numBytes) {
#if defined(_DEBUG) || defined(DEBUG)
						printf("Found pattern");
						for (unsigned int i = 0; i < numBytes; i++) {
							if (!(pBytes[i] & 0xffffff00)) printf(" %02X", pBytes[i]);
							else printf(" ..");
						}
						printf(" at address : %08X\n", address - match + 1);
#endif
						return address - match + 1;
					}
				}
				else {
					match = 0;
				}
			}
			address++;
		}

		return 0;
	}


	unsigned int scanRange(unsigned int startAddress, unsigned int endAddress, unsigned int numBytes, int bytes...) {
		return scanRange(startAddress, endAddress, numBytes, &bytes);
	}

	unsigned int default_start = 0;
	unsigned int default_end = 0;
	unsigned int scan(unsigned int numBytes, int* pBytes) {
		if (!default_start) {
			auto base = (uintptr_t)GetModuleHandleA(NULL);
			auto dos = (IMAGE_DOS_HEADER*)(base);
			auto nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
			default_start = base + nt->OptionalHeader.BaseOfCode + (0x400000 - base);
			default_end = base + nt->OptionalHeader.BaseOfCode + nt->OptionalHeader.SizeOfCode + (0x400000 - base);
		}
		return scanRange(default_start, default_end, numBytes, pBytes);
	}

	unsigned int scan(unsigned int numBytes, int bytes...) {
		return scan(numBytes, &bytes);
	}




	template <typename t> t callAfterFirst(t function, unsigned int numBytes, int bytes...) {
		unsigned int address = scan(numBytes, &bytes);
		if (address) {
			return call(address + numBytes, function);
		}
		else {
#if defined(_DEBUG) || defined(DEBUG)
			printf("Pattern not found for callAfterFirst\n");
#endif
			return nullptr;
		}
	}

	template <typename t> t getAfterFirst(unsigned int numBytes, int bytes...) {
		unsigned int address = scan(numBytes, &bytes);
		if (address) {
			return get<t>(address + numBytes);
		}
		else {
#if defined(_DEBUG) || defined(DEBUG)
			printf("Pattern not found for callAfterFirst\n");
#endif
			return nullptr;
		}
	}

	template <typename t> t getStartingFromFirst(unsigned int numBytes, int bytes...) {
		unsigned int address = scan(numBytes, &bytes);
		if (address) {
			return get<t>(address);
		}
		else {
#if defined(_DEBUG) || defined(DEBUG)
			printf("Pattern not found for callAfterFirst\n");
#endif
			return nullptr;
		}
	}


	template <typename t> t setAfterFirst(t value, unsigned int numBytes, int bytes...) {
		unsigned int address = scan(numBytes, &bytes);
		if (address) {
			return set<t>(address + numBytes, value);
		}
		else {
#if defined(_DEBUG) || defined(DEBUG)
			printf("Pattern not found for callAfterFirst\n");
#endif
			return nullptr;
		}
	}

	//returns the value of the last match
	template <typename t> t setAfterAll(t value, unsigned int numBytes, int bytes...) {
		t ret = 0;
		unsigned int address = scan(numBytes, &bytes);
		while (address) {
			ret = set<t>(address + numBytes, value);
			address = scanRange(address + numBytes, default_end, numBytes, &bytes);
		}
#if defined(_DEBUG) || defined(DEBUG)
		if (!ret) {
			printf("Pattern not found for setAfterAll\n");
		}
#endif
		return ret;
	}
}