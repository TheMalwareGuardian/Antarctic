// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Debug
**/



// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------
// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------



// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Uefi.h
// Root include file for Mde Package UEFI, UEFI_APPLICATION type modules. This is the include file for any module of type UEFI and UEFI_APPLICATION. Uefi modules only use types defined via this include file and can be ported easily to any environment.
#include <Uefi.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/UefiLib.h
// Provides library functions for common UEFI operations. Only available to DXE and UEFI module types. The UEFI Library provides functions and macros that simplify the development of UEFI Drivers and UEFI Applications. These functions and macros help manage EFI events, build simple locks utilizing EFI Task Priority Levels (TPLs), install EFI Driver Model related protocols, manage Unicode string tables for UEFI Drivers, and print messages on the console output and standard error devices.
#include <Library/UefiLib.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/BaseMemoryLib.h
// Provides copy memory, fill memory, zero memory, and GUID functions. The Base Memory Library provides optimized implementations for common memory-based operations. These functions should be used in place of coding your own loops to do equivalent common functions. This allows optimized library implementations to help increase performance.
#include <Library/BaseMemoryLib.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/MemoryAllocationLib.h
// Provides services to allocate and free memory buffers of various memory types and alignments. The Memory Allocation Library abstracts various common memory allocation operations. This library allows code to be written in a phase-independent manner because the allocation of memory in PEI, DXE, and SMM (for example) is done via a different mechanism. Using a common library interface makes it much easier to port algorithms from phase to phase.
#include <Library/MemoryAllocationLib.h>



// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------
// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------



#include <Modules/Module0_PreBoot/Functions/Utils/Utils02Files.h>
#include <Modules/Module0_PreBoot/Functions/Utils/Utils03Debug.h>



// START -> GLOBAL VARIABLES ------------------------------------------------------------------------------------------------------------------
// START -> GLOBAL VARIABLES ------------------------------------------------------------------------------------------------------------------



// File path
CHAR16 *Global_PreBoot_UtilsDebug_LoggingFilePath = L"\\EFI\\Boot\\Debug.txt";



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Logs and prints messages.
	@details        This function formats the message and outputs it to the debug console, standard console, and a log file.


	@param[in]      Format                          A format string followed by arguments (similar to printf).


	@retval         None
**/
VOID
PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(
	IN              CONST CHAR16*                   Format,
	...
)
{
	
	// ---------------------------------------------------------------------------------------------------------------------
	// Variables
	CHAR16 MessageUser[1024];
	CHAR16 MessageFinal[1048];
	CHAR8 MessageFinalAscii[1048];
	VA_LIST Marker;


	// ---------------------------------------------------------------------------------------------------------------------
	// Retrieves a pointer to the beginning of a variable argument list, based on the name of the parameter that immediately precedes the variable argument list.
	// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Base.h#L661
	VA_START(Marker, Format);


	// ---------------------------------------------------------------------------------------------------------------------
	// Produces a Null-terminated Unicode string in an output buffer based on a Null-terminated Unicode format string and a VA_LIST argument list.
	// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/PrintLib.h#L242
	UnicodeVSPrint(MessageUser, sizeof(MessageUser), Format, Marker);


	// ---------------------------------------------------------------------------------------------------------------------
	// Terminates the use of a variable argument list.
	// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Base.h#L691
	VA_END(Marker);


	// ---------------------------------------------------------------------------------------------------------------------
	// Produces a Null-terminated Unicode string in an output buffer based on a Null-terminated Unicode format string and variable argument list.
	// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/PrintLib.h#L338
	UnicodeSPrint (MessageFinal, sizeof(MessageFinal), L"%s", MessageUser);


	// ---------------------------------------------------------------------------------------------------------------------
	// Debug output

	// Convert CHAR16 to CHAR8 for debugging
	// Convert a Null-terminated Unicode string to a Null-terminated ASCII string.
	// https://github.com/tianocore/edk2/blob/master/MdePkg/Library/BaseLib/SafeString.c#L2650
	UnicodeStrToAsciiStrS(MessageFinal, MessageFinalAscii, sizeof(MessageFinalAscii));

	// Output debug message
	// https://github.com/tianocore/tianocore.github.io/wiki/EDK-II-Debugging
	DEBUG((DEBUG_INFO, "%a", MessageFinalAscii));


	// ---------------------------------------------------------------------------------------------------------------------
	// Console printing
	Print(L"%s", MessageFinal);


	// -----------------------------------------------------------------------------------------------------------------
	// File logging
	PreBoot_UtilsFiles_AppendToLogFile(Global_PreBoot_UtilsDebug_LoggingFilePath, MessageFinal);
}



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
