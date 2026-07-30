// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Functions SetUp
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



// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------
// START -> LOCAL -----------------------------------------------------------------------------------------------------------------------------



#include <Modules/Module0_PreBoot/Functions/Utils/Utils00Screen.h>
#include <Modules/Module0_PreBoot/Functions/Utils/Utils01Banner.h>
#include <Modules/Module0_PreBoot/Functions/Utils/Utils02Files.h>
#include <Modules/Module0_PreBoot/Functions/Utils/Utils03Debug.h>



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------




/**
	@brief          Performs all pre-boot environment setup before the main boot flow begins.
	@details        This function initialises the debug log file, configures the console to its maximum available text resolution, and displays the bootkit banner image. It must be called as the very first step in UefiMain, before any other boot logic executes.


	@retval         EFI_SUCCESS                 All setup steps completed successfully.
	@retval         Other                       An error occurred during log file creation or banner display.
**/
EFI_STATUS
PreBoot_FunctionsSetup_Configure()
{
	// ---------------------------------------------------------------------------------------------------------------------
	// Hello


	// ---------------------------------------------------------------------------------------------------------------------
	// Variables
	EFI_STATUS Status;


	// ---------------------------------------------------------------------------------------------------------------------
	// Set the console to its maximum available text resolution
	// This ensures banners and output are displayed clearly at the highest fidelity the firmware supports
	PreBoot_UtilsScreen_SetMaxTextMode();


	// ---------------------------------------------------------------------------------------------------------------------
	// Create debug log file
	Status = PreBoot_UtilsFiles_CreateLogFile(Global_PreBoot_UtilsDebug_LoggingFilePath);

	// Failed
	if (EFI_ERROR(Status))
	{
		PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Functions/Setup.c] (Configure) - PreBoot_UtilsFiles_CreateLogFile failed: %r (%llx).\r\n", Status, Status);
		return Status;
	}

	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Functions/Setup.c] (Configure) - Log file created successfully\r\n");


	// ---------------------------------------------------------------------------------------------------------------------
	// Display banner image
	PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[INFO] AntarcticBootkit -> Boot [Functions/Setup.c] (Configure) - Display banner image\r\n");

	EFI_GRAPHICS_OUTPUT_PROTOCOL *GraphicsOutput = NULL;
	Status = gBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID**)&GraphicsOutput);

	// Failed
	if (EFI_ERROR(Status))
	{
		PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Functions/Setup.c] (Configure) - gBS->LocateProtocol [gEfiGraphicsOutputProtocolGuid] failed: %r (%llx).\r\n", Status, Status);
		return Status;
	}

	Status = PreBoot_UtilsBanner_PrintBannerBmp(GraphicsOutput, 1);

	// Failed
	if (EFI_ERROR(Status))
	{
		PreBoot_UtilsDebug_DebuggingAndPrintingAndLogging(L"[FAIL] AntarcticBootkit -> Boot [Functions/Setup.c] (Configure) - PreBoot_UtilsBanner_PrintBannerBmp failed: %r (%llx).\r\n", Status, Status);
		return Status;
	}


	// ---------------------------------------------------------------------------------------------------------------------
	// Stall 5 seconds to display the banner
	// https://uefi.org/specs/UEFI/2.11/07_Services_Boot_Services.html#efi-boot-services-stall
	gBS->Stall(5 * 1000 * 1000);


	// ---------------------------------------------------------------------------------------------------------------------
	// Bye


	// ---------------------------------------------------------------------------------------------------------------------
	// Return
	return EFI_SUCCESS;
}



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
