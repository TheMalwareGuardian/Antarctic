// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------



/**
	@file

	Utils Pattern
**/



// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------
// START -> FUNCTIONS -------------------------------------------------------------------------------------------------------------------------



/**
	@brief          Searches for a specified pattern in a memory region.
	@details        This function searches for the specified pattern (byte sequence) in the memory region defined. It compares the memory content against the provided pattern, which can contain wildcard bytes to represent don't care values. If the pattern is found within the specified memory region, the pointer is updated with the address of the FIRST OCCURRENCE.


	@param[in]      Pattern                     The pattern to search for.
	@param[in]      Wildcard                    The wildcard value used in the pattern to match "any" byte..
	@param[in]      PatternLength               The length of the pattern to search for.
	@param[in]      Base                        The base address of the memory region to search within.
	@param[in]      Size                        The size of the memory region to search within.
	@param[out]     Found                       On return, points to the address of the first occurrence of the pattern if found.


	@retval         EFI_SUCCESS                 The pattern was found, and Found is updated with the address of the first occurrence.
	@retval         EFI_NOT_FOUND               The pattern was not found within the specified memory region.
	@retval         EFI_INVALID_PARAMETER       One or more input parameters are invalid.
**/
EFI_STATUS
Boot_UtilsPattern_FindPattern(
	IN              CONST UINT8*                Pattern,
	IN              UINT8                       Wildcard,
	IN              UINT32                      PatternLength,
	IN              CONST VOID*                 Base,
	IN              UINT32                      Size,
	OUT             VOID                        **Found
);



/**
	@brief          Searches the entire UEFI memory map for all occurrences of a specified byte pattern, returning the first valid match found outside the bounds of the currently loaded image.
	@details        This function retrieves the current UEFI memory map and iterates through every descriptor entry in physical address ascending order (as returned by the firmware), restricting the scan to memory regions that are likely to contain executable code or loaded images: EfiConventionalMemory, EfiLoaderCode, EfiLoaderData, EfiBootServicesCode, EfiBootServicesData, EfiACPIReclaimMemory, and EfiACPIMemoryNVS. For each eligible region, a sliding scan window repeatedly calls Boot_UtilsPattern_FindPattern() to locate every occurrence of the pattern within that region. Matches that fall within the bounds of the currently executing image are automatically discarded to prevent self-referential results. The UEFI firmware returns the memory map descriptors sorted in ascending physical address order. When GRUB calls gBS->LoadImage() to load the vmlinuz image, the firmware allocates memory for the PE image and places it at the lowest available EfiLoaderCode region, that is, the first EfiLoaderCode descriptor in ascending address order. This is the region from which the vmlinuz EFI stub will actually execute. The PE entry point, and all functions inside the stub, live at addresses within this region. In practice, multiple copies of the same byte pattern are found in memory at the time the GrubEfiStartImage hook fires: 1 - A copy in the first EfiLoaderCode region (~15MB at a low address) -> This is the vmlinuz image as loaded by GRUB via LoadImage. Execution flows through this region. Hooks installed here will be reached when the stub executes. 2 - A copy in a larger EfiLoaderCode region (32MB at a higher address, e.g. 0xBE000000) -> This appears to be a separate mapping or staging area of the same vmlinuz binary. Execution does NOT flow through this region in the normal boot path. Hooks installed here will never fire because the vmlinuz stub never executes from this address range. 3 - Copies in EfiLoaderData regions -> These are data copies or runtime relocation artifacts. Not executable, never reached. 4 - Copies in EfiBootServicesData -> These are incidental copies in firmware data structures. Not executable, never reached. A previous version of this function attempted to prioritize matches in EfiLoaderCode regions larger than 16MB as "probable kernel candidates". This heuristic was incorrect because it caused the function to skip the first (correct) region and return an address in the larger staging region where the hook silently does nothing. The correct behavior is to return the first match in ascending physical address order, which is always the one in the executable region where the vmlinuz stub actually runs. All matches found during the scan are printed to the console for diagnostic purposes, clearly labeled as stored (for the first valid match) or ignored (for subsequent ones). A hexdump of 40 bytes before and after each match is also printed for immediate visual inspection of the surrounding context. The output parameter Found receives the address of the first valid match found outside the bounds of the currently loaded image, in physical address ascending order.


	@param[in]      Pattern                     Pointer to the byte pattern to search for. Wildcard positions in the pattern are matched against any byte value.
	@param[in]      Wildcard                    The byte value used within Pattern to indicate a position that matches any byte in the target memory.
	@param[in]      PatternLength               The length in bytes of the Pattern buffer.
	@param[out]     Found                       On success, receives a pointer to the address of the first valid match found outside the bounds of the currently loaded image, in physical address ascending order.


	@retval         EFI_SUCCESS                 At least one valid match was found. Found is updated with the address of the first occurrence.
	@retval         EFI_NOT_FOUND               The pattern was not found in any eligible memory region after filtering self-image matches.
	@retval         EFI_INVALID_PARAMETER       Found is NULL, Pattern is NULL, or PatternLength is zero.
	@retval         EFI_OUT_OF_RESOURCES        Memory allocation for the memory map buffer failed.
	@retval         Other                       An unexpected error code returned by gBS->GetMemoryMap() during the initial size query or the actual retrieval call.
**/
EFI_STATUS
Boot_UtilsPattern_FindPatternInMemoryMap(
	IN              CONST UINT8                 *Pattern,
	IN              UINT8                       Wildcard,
	IN              UINT32                      PatternLength,
	OUT             VOID                        **Found
);



/**
	@brief          Replaces all occurrences of a string within a memory buffer with a replacement string of equal length.
	@details        This function scans the provided memory buffer for all occurrences of SearchString and overwrites each match in-place with ReplaceString. Because the operation is performed directly on the mapped memory region, both strings must have identical lengths, this avoids any byte displacement or corruption of the surrounding data layout, making the function safe for use on firmware-mapped images. A typical use case is branding a modified kernel image, for example replacing every occurrence of "Linux version" with a custom string (e.g. "$TMG = GOAT$7") to leave a recognisable signature that confirms the bootkit's payload has been applied correctly. Scanning advances one byte past the start of each match so that overlapping occurrences are not missed.


	@param[in]      Buffer                      The base address of the memory region to scan.
	@param[in]      Size                        The size of the memory region to scan, in bytes.
	@param[in]      SearchString                The ASCII string to search for.
	@param[in]      ReplaceString               The ASCII string to write in place of each match. Must be the same length as SearchString.


	@retval         UINTN                       The number of occurrences successfully replaced.
	@retval         0                           No occurrences were found, or one or more input parameters are invalid.
**/
UINTN
Boot_UtilsPattern_ReplaceAllOccurrencesOfString(
	IN              UINT8                       *Buffer,
	IN              UINT64                      Size,
	IN              CHAR8                       *SearchString,
	IN              CHAR8                       *ReplaceString
);



// --------------------------------------------------------------------------------------------------------------------------------------------
// --------------------------------------------------------------------------------------------------------------------------------------------
