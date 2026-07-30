// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Screen
**/



// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------
// START -> LIBRARIES -------------------------------------------------------------------------------------------------------------------------



// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Uefi.h
// Root include file for Mde Package UEFI, UEFI_APPLICATION type modules. This is the include file for any module of type UEFI and UEFI_APPLICATION. Uefi modules only use types defined via this include file and can be ported easily to any environment.
#include <Uefi.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/UefiBootServicesTableLib.h
// Provides a service to retrieve a pointer to the EFI Boot Services Table. Only available to DXE and UEFI module types.
#include <Library/UefiBootServicesTableLib.h>

// https://github.com/tianocore/edk2/blob/master/MdePkg/Include/Library/UefiLib.h
// Provides library functions for common UEFI operations. Only available to DXE and UEFI module types. The UEFI Library provides functions and macros that simplify the development of UEFI Drivers and UEFI Applications. These functions and macros help manage EFI events, build simple locks utilizing EFI Task Priority Levels (TPLs), install EFI Driver Model related protocols, manage Unicode string tables for UEFI Drivers, and print messages on the console output and standard error devices.
#include <Library/UefiLib.h>



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Attempts to set the UEFI text console to its maximum mode (largest resolution).
*/
VOID
PreBoot_UtilsScreen_SetMaxTextMode()
{
	// ---------------------------------------------------------------------------------------------------------------------
	// Variables

	// Pointer to the UEFI Console Output protocol (used for text printing and mode control).
	EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut = gST->ConOut;

	// Total number of supported text modes (each mode = different cols x rows combination).
	INT32 MaxMode = ConOut->Mode->MaxMode;

	// Start with the current mode as the "best" one by default.
	INT32 BestMode = ConOut->Mode->Mode;

	// Variables to store the best resolution (columns and rows) found so far.
	UINTN BestCols = 0, BestRows = 0;


	// ---------------------------------------------------------------------------------------------------------------------
	// Loop through all possible modes (from 0 to MaxMode - 1). For each mode, we query how many columns and rows it supports.

	for (INT32 i = 0; i < MaxMode; i++)
	{
		UINTN Cols, Rows;

		// QueryMode gives us the number of text columns and rows for mode 'i'.
		if (EFI_ERROR(ConOut->QueryMode(ConOut, i, &Cols, &Rows)))
		{
			// Skip to the next mode if error occurs
			continue;
		}

		// If this mode has more total characters (Cols * Rows) than the best so far, update BestMode and store its Cols and Rows.
		if (Cols * Rows > BestCols * BestRows)
		{
			BestCols = Cols;
			BestRows = Rows;
			BestMode = i;
		}
	}


	// ---------------------------------------------------------------------------------------------------------------------
	// At this point, BestMode stores the index of the mode with the largest resolution, and BestCols/BestRows hold its dimensions.


	// ---------------------------------------------------------------------------------------------------------------------
	// Switch to the mode we found as "best".
	ConOut->SetMode(ConOut, BestMode);
}



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
