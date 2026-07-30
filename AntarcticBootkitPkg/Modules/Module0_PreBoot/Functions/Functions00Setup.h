// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Functions SetUp
**/



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Performs all pre-boot environment setup before the main boot flow begins.
	@details        This function initialises the debug log file, configures the console to its maximum available text resolution, and displays the bootkit banner image. It must be called as the very first step in UefiMain, before any other boot logic executes.


	@retval         EFI_SUCCESS                 All setup steps completed successfully.
	@retval         Other                       An error occurred during log file creation or banner display.
**/
EFI_STATUS
PreBoot_FunctionsSetup_Configure();



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
