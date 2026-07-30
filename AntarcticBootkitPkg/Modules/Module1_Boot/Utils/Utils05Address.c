// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Address
**/



// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------
// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------



// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Uefi.h
// Root include file for Mde Package UEFI, UEFI_APPLICATION type modules. This is the include file for any module of type UEFI and UEFI_APPLICATION. Uefi modules only use types defined via this include file and can be ported easily to any environment.
#include <Uefi.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/UefiLib.h
// Provides library functions for common UEFI operations. Only available to DXE and UEFI module types. The UEFI Library provides functions and macros that simplify the development of UEFI Drivers and UEFI Applications. These functions and macros help manage EFI events, build simple locks utilizing EFI Task Priority Levels (TPLs), install EFI Driver Model related protocols, manage Unicode string tables for UEFI Drivers, and print messages on the console output and standard error devices.
#include <Library/UefiLib.h>



// START -> STRUCTURES ------------------------------------------------------------------------------------------------------------------------
// START -> STRUCTURES ------------------------------------------------------------------------------------------------------------------------



#include <Modules/Module0_PreBoot/Functions/Utils/Utils03Debug.h>
#include <Modules/Module1_Boot/Structures/Structures01PortableExecutable.h>



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Locate the start address of a function in a Linux GRUB (ELF/EFI) binary.
	@details        Unlike Windows PE images (which provide unwind/exception tables to locate function boundaries), Linux GRUB binaries (ELF/EFI) compiled with CET (Control-flow Enforcement Technology) use the endbr64 instruction at the entry point of each function. The endbr64 instruction (opcode: F3 0F 1E FA) is emitted by compilers to support Intel CET's Indirect Branch Tracking (IBT). It acts as a marker that must appear at the beginning of every valid function entry point, so that indirect calls/jumps can only target legitimate entries. This function scans backwards in memory from a known address inside a function until it finds the nearest endbr64 marker. The address of that marker is returned as the function's start address. A safety limit is imposed to avoid scanning arbitrarily large regions or crossing outside the code section.


	@param[in]      ImageBase                   The base address of the PE image.
	@param[in]      NtHeaders                   A pointer to the NT Headers of the PE image (unused for Linux/GRUB, kept for compatibility).
	@param[in]      AddressInFunction           An address somewhere inside the function whose start is to be located.


	@retval         UINT8*                      Returns a pointer to the start address of the function, or NULL if the function start address could not be determined.
**/
UINT8*
Boot_UtilsAddress_FindStartAddressLinux(
	IN              CONST UINT8*                ImageBase,
	IN              PEFI_IMAGE_NT_HEADERS       NtHeaders,
	IN              CONST UINT8*                AddressInFunction
)
{
	// ---------------------------------------------------------------------------------------------------------------------
	// Hello
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Hello\r\n");


	// ---------------------------------------------------------------------------------------------------------------------
	// Check if AddressInFunction pointer is null
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Check if AddressInFunction pointer is null\r\n");

	// Failed
	if (AddressInFunction == NULL)
	{
		PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Check [Check if AddressInFunction pointer is null].\r\n");
		return NULL;
	}

	// ---------------------------------------------------------------------------------------------------------------------
	// Show the provided pointer
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Input address: %p (offset %lx)\r\n", AddressInFunction, (UINTN)(AddressInFunction - ImageBase));


	// ---------------------------------------------------------------------------------------------------------------------
	// Variables
	CONST UINTN MaxBackwardsScan = 0x2000;


	// ---------------------------------------------------------------------------------------------------------------------
	// Start backwards scan
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Start backwards scan (limit: %u bytes)\r\n", MaxBackwardsScan);

	for (UINTN i = 0; i < MaxBackwardsScan; i++)
	{
		CONST UINT8* candidate = AddressInFunction - i;

		// -----------------------------------------------------------------------------------------------------------------
		// Check for endbr64 (F3 0F 1E FA)
		if (candidate[0] == 0xF3 && candidate[1] == 0x0F && candidate[2] == 0x1E && candidate[3] == 0xFA)
		{

			// -------------------------------------------------------------------------------------------------------------
			// Match found
			PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Found function entry!\r\n");
			PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Candidate address: %p (offset %lx)\r\n", candidate, (UINTN)(candidate - ImageBase));
			PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - Found function start at offset %lx\r\n", (UINTN)(candidate - ImageBase));


			// -------------------------------------------------------------------------------------------------------------
			// Return
			return (UINT8*)candidate;
		}
	}


	// ---------------------------------------------------------------------------------------------------------------------
	// Match not found
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinux) - No function start found near %lx\r\n", (UINTN)(AddressInFunction - ImageBase));


	// ---------------------------------------------------------------------------------------------------------------------
	// Bye


	// ---------------------------------------------------------------------------------------------------------------------
	// Return
	return NULL;
}



/**
	@brief          Locate the start address of a function in a Linux kernel (ELF) binary.
	@details        In Linux kernel code (ELF, non-CET), functions usually start with the instruction `push rbp` (0x55). Another common case is a `call` instruction (`E8 xx xx xx xx`) whose target immediately begins with `push rbp` (0x55). This function scans backwards from a given address until it finds either a standalone `push rbp` or a `call` followed by `push rbp`.


	@param[in]      ImageBase          Base address of the ELF image in memory.
	@param[in]      AddressInFunction  Pointer somewhere inside the function.


	@retval         UINT8*             Pointer to the function start (prologue), or NULL if not found.
**/
UINT8*
Boot_UtilsAddress_FindStartAddressLinuxKernel(
	IN CONST        UINT8              *ImageBase,
	IN CONST        UINT8              *AddressInFunction
)
{
	// -----------------------------------------------------------------------------------------------------------------
	// Sanity check
	if (AddressInFunction == NULL) {
		PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinuxKernel) - Input address is NULL\r\n");
		return NULL;
	}

	// -----------------------------------------------------------------------------------------------------------------
	// Variables
	CONST UINTN MaxBackwardsScan = 0x2000;

	// -----------------------------------------------------------------------------------------------------------------
	// Scan backwards
	for (UINTN i = 0; i < MaxBackwardsScan; i++)
	{
		CONST UINT8 *candidate = AddressInFunction - i;

		// Check for "push rbp" (0x55)
		if (candidate[0] == 0x55)
		{
			// Debug: dump a few bytes before the 0x55
			PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinuxKernel) - Found 0x55 at offset %lx, dumping 8 bytes before:\r\n", (UINTN)(candidate - ImageBase));

			//for (INTN j = -8; j <= 0; j++)
			//{
			//	Print(L"  [%02d] %02x\r\n", j, candidate[j]);
			//}

			// Case 2: check if there's a CALL (0xE8) exactly 5 bytes before
			if ((candidate - 5)[0] == 0xE8)
			{
				PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinuxKernel) - Found CALL leading to function prologue at offset %lx\r\n", (UINTN)(candidate - ImageBase));

				// Return at the push rbp
				return (UINT8*)candidate;
			}

			// Case 1: standalone push rbp
			PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinuxKernel) - Found function prologue at offset %lx (push rbp)\r\n", (UINTN)(candidate - ImageBase));
			return (UINT8*)candidate;
		}
	}


	// -----------------------------------------------------------------------------------------------------------------
	// Not found
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Utils/Address.c] (FindStartAddressLinuxKernel) - No function start found near offset %lx\r\n", (UINTN)(AddressInFunction - ImageBase));
	return NULL;
}



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
