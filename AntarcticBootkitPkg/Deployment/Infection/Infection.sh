#!/usr/bin/env bash
set -Eeuo pipefail

# =============================================================================
# UEFI COMPONENT DEPLOYMENT RESEARCH UTILITY
# =============================================================================
#
# Description:
#   Interactive Bash utility for UEFI component deployment research.
#
# Features:
#   1. Install required dependencies.
#   2. Generate RSA-3072 Secure Boot certificates.
#   3. Sign EFI applications.
#   4. Verify EFI application signatures.
#   5. List enrolled MOK certificates.
#   6. Request MOK certificate enrollment.
#   7. Calculate EFI application SHA-256 hashes.
#   8. Inspect Secure Boot status.
#   9. Inspect existing UEFI boot entries.
#  10. Mount the EFI System Partition (ESP).
#  11. Unmount the EFI System Partition (ESP).
#  12. Deploy a user-provided signed UEFI Shell to the ESP.
#  13. Deploy a user-provided custom UEFI PE loader to the ESP.
#
# =============================================================================

# Resolve the script directory.
BASE_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

# Define local asset directories.
ASSETS_DIR="$BASE_DIR/Assets"
CERT_DIR="$ASSETS_DIR/Certificates"
SHELL_DIR="$ASSETS_DIR/Shell"
LOADER_DIR="$ASSETS_DIR/Loader"
BOOTKIT_DIR="$ASSETS_DIR/Bootkits"

# Create local directories.
mkdir -p "$CERT_DIR" "$SHELL_DIR" "$LOADER_DIR" "$BOOTKIT_DIR"

# Define terminal colors.
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m'


# =============================================================================
# GENERAL UTILITIES
# =============================================================================

# Print an informational message.
info() {
	printf '%b[+]%b %s\n' "$GREEN" "$NC" "$*"
}

# Print a warning message.
warn() {
	printf '%b[!]%b %s\n' "$YELLOW" "$NC" "$*"
}

# Print an error message.
error() {
	printf '%b[-]%b %s\n' "$RED" "$NC" "$*" >&2
}

# Print a section heading.
section() {
	printf '\n%b%s%b\n' "$BLUE" "$*" "$NC"
	printf '%s\n' "------------------------------------------------------------"
}

# Wait for user input.
pause() {
	echo
	read -r -p "Press Enter to continue..." _ || true
}

# Check whether a required executable is available.
require_tool() {
	command -v "$1" >/dev/null 2>&1 || {
		error "Missing dependency: $1"
		return 1
	}
}

# Request explicit confirmation before an operation.
confirm_action() {
	local answer

	read -r -p "$1 [y/N]: " answer
	[[ "$answer" == "y" || "$answer" == "Y" ]]
}

# Validate a certificate name.
validate_certificate_name() {
	[[ "$1" =~ ^[a-zA-Z0-9_-]+$ ]] || {
		error "Use only letters, numbers, underscores and hyphens."
		return 1
	}
}

# Validate that a selected file exists and has an .efi extension.
validate_efi_file() {
	local input="$1"

	[[ -f "$input" ]] || {
		error "File not found: $input"
		return 1
	}

	[[ "${input,,}" == *.efi ]] || {
		error "Expected an .efi application: $input"
		return 1
	}
}


# =============================================================================
# DEPENDENCIES
# =============================================================================

# Install utilities required for certificate management and UEFI inspection.
install_requirements() {
	section "Install Requirements"

	require_tool apt-get || return 1

	sudo apt-get update
	sudo apt-get install -y openssl sbsigntool mokutil efibootmgr util-linux

	info "Required packages installed successfully."
}


# =============================================================================
# CERTIFICATE MANAGEMENT
# =============================================================================

# Generate an RSA-3072 private key and a self-signed X.509 certificate.
# Export the certificate in PEM and DER formats.
generate_certificate() {
	section "Generate Secure Boot Certificate"

	require_tool openssl || return 1

	local name key pem der

	read -r -p "Certificate name: " name
	validate_certificate_name "$name" || return 1

	key="$CERT_DIR/$name.key"
	pem="$CERT_DIR/$name.crt"
	der="$CERT_DIR/$name.der"

	# Prevent accidental replacement of existing certificate material.
	if [[ -e "$key" || -e "$pem" || -e "$der" ]]; then
		error "Certificate files already exist for: $name"
		return 1
	fi

	# Generate the private key and certificate.
	(
		umask 077
		openssl req -new -x509 -newkey rsa:3072 -sha256 -nodes -days 3650 -subj "/CN=$name/" -keyout "$key" -out "$pem"
		openssl x509 -in "$pem" -outform DER -out "$der"
	)

	info "Certificate generated successfully."
	echo "Private key: $key"
	echo "PEM:         $pem"
	echo "DER:         $der"

	warn "Keep the private key secure."
}

# Sign an EFI application and save the signed copy beside the original.
sign_efi() {
	section "Sign EFI Application"

	require_tool sbsign || return 1
	require_tool sbverify || return 1

	local input name key cert directory filename stem output

	read -r -p "EFI application path: " input
	validate_efi_file "$input" || return 1

	read -r -p "Certificate name: " name
	validate_certificate_name "$name" || return 1

	key="$CERT_DIR/$name.key"
	cert="$CERT_DIR/$name.crt"

	[[ -f "$key" && -f "$cert" ]] || {
		error "Certificate or private key not found."
		return 1
	}

	# Construct the output filename in the source directory.
	directory="$(dirname -- "$input")"
	filename="$(basename -- "$input")"
	stem="${filename%.*}"
	output="$directory/${stem}_signed.efi"

	[[ ! -e "$output" ]] || {
		error "Signed output already exists: $output"
		return 1
	}

	# Sign and verify the EFI application.
	sbsign --key "$key" --cert "$cert" --output "$output" "$input" || return 1
	sbverify --cert "$cert" "$output" || return 1

	info "Signed EFI application: $output"
}

# Verify an EFI application's signature against a PEM certificate.
verify_efi() {
	section "Verify EFI Application Signature"

	require_tool sbverify || return 1

	local input name cert

	read -r -p "Signed EFI application path: " input
	validate_efi_file "$input" || return 1

	read -r -p "Certificate name: " name
	validate_certificate_name "$name" || return 1

	cert="$CERT_DIR/$name.crt"

	[[ -f "$cert" ]] || {
		error "Certificate not found: $cert"
		return 1
	}

	sbverify --cert "$cert" "$input" || return 1

	info "EFI application signature verified successfully."
	info "Certificate: $cert"
}

# Display certificates currently enrolled in the MOK database.
list_mok_certificates() {
	section "Enrolled MOK Certificates"

	require_tool mokutil || return 1

	sudo mokutil --list-enrolled
}

# Request enrollment of a DER certificate into the MOK database.
enroll_mok_certificate() {
	section "Enroll Certificate into MOK Database"

	require_tool mokutil || return 1
	require_tool openssl || return 1

	local cert

	read -r -p "DER certificate path: " cert

	[[ -f "$cert" ]] || {
		error "Certificate not found: $cert"
		return 1
	}

	# Display certificate information before enrollment.
	openssl x509 -inform DER -in "$cert" -noout -subject -fingerprint -sha256 || return 1

	warn "Enrollment must be confirmed through MokManager after reboot."

	confirm_action "Request MOK certificate enrollment?" || return 0

	sudo mokutil --import "$cert" || return 1

	info "MOK enrollment request submitted."
}


# =============================================================================
# UEFI INSPECTION
# =============================================================================

# Calculate the SHA-256 digest of an EFI application.
calculate_efi_hash() {
	section "Calculate EFI Binary Hash"

	require_tool sha256sum || return 1

	local input

	read -r -p "EFI application path: " input
	validate_efi_file "$input" || return 1

	sha256sum "$input"

	warn "The whole-file digest may differ from the Authenticode digest."
}

# Inspect Secure Boot status and UEFI boot mode.
check_secure_boot() {
	section "Secure Boot Status"

	require_tool mokutil || return 1

	mokutil --sb-state || true

	if [[ -d /sys/firmware/efi ]]; then
		info "System booted in UEFI mode."
	else
		warn "System did not boot in UEFI mode."
	fi
}

# Display existing firmware boot entries without modifying NVRAM.
list_boot_entries() {
	section "UEFI Boot Entries"

	require_tool efibootmgr || return 1

	sudo efibootmgr -v
}


# =============================================================================
# EFI SYSTEM PARTITION
# =============================================================================

# Mount a uniquely identified EFI System Partition at a selected directory.
mount_esp() {
	section "Mount EFI System Partition"
	require_tool lsblk || return 1
	require_tool findmnt || return 1
	require_tool mountpoint || return 1

	local esp_guid="c12a7328-f81f-11d2-ba4b-00a0c93ec93b"
	local device mount_dir existing
	local -a partitions

	mapfile -t partitions < <(
		lsblk -rpn -o NAME,PARTTYPE |
		awk -v guid="$esp_guid" 'tolower($2) == guid {print $1}'
	)

	if [[ ${#partitions[@]} -eq 0 ]]; then
		error "No EFI System Partition detected."
		return 1
	fi
	if [[ ${#partitions[@]} -gt 1 ]]; then
		error "Multiple EFI System Partitions detected; automatic selection aborted."
		printf '    %s\n' "${partitions[@]}"
		return 1
	fi

	device="${partitions[0]}"
	existing="$(findmnt -rn -S "$device" -o TARGET | head -n 1 || true)"
	if [[ -n "$existing" ]]; then
		info "ESP already mounted at: $existing"
		return 0
	fi

	read -r -p "Mount directory [/mnt/esp]: " mount_dir
	mount_dir="${mount_dir:-/mnt/esp}"
	if [[ "$mount_dir" != /* || "$mount_dir" == "/" ]]; then
		error "Enter an absolute directory path other than /."
		return 1
	fi
	if [[ -L "$mount_dir" ]]; then
		error "Mount directory cannot be a symbolic link."
		return 1
	fi
	if mountpoint -q "$mount_dir"; then
		error "Directory is already a mount point: $mount_dir"
		return 1
	fi
	if [[ -d "$mount_dir" ]] && [[ -n "$(ls -A -- "$mount_dir")" ]]; then
		error "Mount directory is not empty: $mount_dir"
		return 1
	fi

	info "ESP device: $device"
	info "Mount directory: $mount_dir"
	confirm_action "Mount this ESP?" || return 0
	sudo mkdir -p -- "$mount_dir"
	sudo mount -- "$device" "$mount_dir"
	info "ESP mounted successfully at: $mount_dir"
}

# Unmount only a directly mounted, GPT-identified EFI System Partition.
unmount_esp() {
	section "Unmount EFI System Partition"
	require_tool findmnt || return 1
	require_tool lsblk || return 1
	require_tool mountpoint || return 1

	local mount_dir device resolved parttype
	local esp_guid="c12a7328-f81f-11d2-ba4b-00a0c93ec93b"

	read -r -p "ESP mount directory [/mnt/esp]: " mount_dir
	mount_dir="${mount_dir:-/mnt/esp}"
	if [[ "$mount_dir" != /* || "$mount_dir" == "/" ]]; then
		error "Enter an absolute directory path other than /."
		return 1
	fi
	if ! mountpoint -q "$mount_dir"; then
		error "Directory is not a mount point: $mount_dir"
		return 1
	fi

	device="$(findmnt -rn -M "$mount_dir" -o SOURCE)" || return 1
	resolved="$(readlink -f -- "$device" 2>/dev/null || true)"
	if [[ ! -b "$resolved" ]]; then
		error "Mounted source is not a block device (bind/overlay mounts are unsupported): $device"
		return 1
	fi
	parttype="$(lsblk -dn -o PARTTYPE "$resolved" 2>/dev/null | tr '[:upper:]' '[:lower:]' | xargs)"
	if [[ "$parttype" != "$esp_guid" ]]; then
		error "Mounted device is not a GPT-identified ESP: $device"
		return 1
	fi

	info "ESP device: $device"
	info "Mount point: $mount_dir"
	if [[ "$mount_dir" == "/boot/efi" || "$mount_dir" == "/efi" ]]; then
		warn "This may be your system ESP mount; unmounting it can disrupt updates."
	fi
	confirm_action "Unmount this ESP?" || return 0
	sync
	sudo umount -- "$mount_dir"
	info "ESP unmounted successfully."
}

# Ask the user to select an already mounted EFI System Partition.
# Return the selected mount point on stdout.
select_esp() {
	local esp fs_type device resolved parttype
	local esp_guid="c12a7328-f81f-11d2-ba4b-00a0c93ec93b"

	require_tool lsblk || return 1
	require_tool findmnt || return 1
	require_tool mountpoint || return 1

	info "Available partitions:" >&2
	lsblk -o NAME,FSTYPE,LABEL,SIZE,PARTTYPE,MOUNTPOINTS >&2

	echo >&2
	read -r -p "Mounted ESP directory (e.g. /boot/efi): " esp

	[[ -d "$esp" ]] || {
		error "Directory does not exist: $esp"
		return 1
	}

	mountpoint -q -- "$esp" || {
		error "Selected directory is not a mount point: $esp"
		return 1
	}

	# Use the exact mount point, not a filesystem mounted above this directory.
	fs_type="$(findmnt -rn -M "$esp" -o FSTYPE)" || return 1
	[[ "$fs_type" == "vfat" ]] || {
		error "Expected a FAT filesystem; detected: $fs_type"
		return 1
	}

	device="$(findmnt -rn -M "$esp" -o SOURCE)" || return 1
	resolved="$(readlink -f -- "$device" 2>/dev/null || true)"
	[[ -b "$resolved" ]] || {
		error "ESP source is not a block device: $device"
		return 1
	}

	parttype="$(lsblk -dn -o PARTTYPE "$resolved" 2>/dev/null | tr '[:upper:]' '[:lower:]' | xargs)"
	[[ "$parttype" == "$esp_guid" ]] || {
		error "Selected partition is not a GPT EFI System Partition: $device"
		return 1
	}

	printf '%s\n' "$esp"
}

# Validate an ESP-relative destination path.
# The path must be beneath EFI/ and end with .efi.
validate_esp_destination() {
	local destination="$1"
	local component
	local -a components

	[[ -n "$destination" && "$destination" != /* && "$destination" != *\\* ]] || {
		error "Use a relative ESP path such as EFI/Boot/Shell.efi."
		return 1
	}

	[[ "${destination,,}" == efi/* && "${destination,,}" == *.efi ]] || {
		error "Destination must be an .efi file beneath EFI/."
		return 1
	}

	# Reject empty components and directory traversal.
	IFS='/' read -r -a components <<< "$destination"

	for component in "${components[@]}"; do
		[[ -n "$component" && "$component" != "." && "$component" != ".." ]] || {
			error "Invalid destination path."
			return 1
		}
	done
}

# Check that the destination path does not traverse symbolic links.
check_destination_path() {
	local esp="$1"
	local relative="$2"
	local current="$esp"
	local component
	local -a components

	IFS='/' read -r -a components <<< "$relative"

	for component in "${components[@]}"; do
		current="$current/$component"

		if sudo test -L "$current"; then
			error "Symbolic link detected: $current"
			return 1
		fi
	done
}

# Deploy an EFI application to a user-selected destination on the ESP.
deploy_efi_file() {
	local source="$1"
	local esp="$2"
	local relative="$3"
	local destination parent backup="" timestamp temp

	validate_efi_file "$source" || return 1
	validate_esp_destination "$relative" || return 1
	check_destination_path "$esp" "$relative" || return 1

	destination="$esp/$relative"
	parent="$(dirname -- "$destination")"

	section "Deploy EFI Application"

	info "Source:      $source"
	info "Destination: $destination"

	# Detect an existing file and request explicit overwrite permission.
	if sudo test -e "$destination"; then
		warn "The destination file already exists."
		warn "Existing file: $destination"
		warn "Replacing an EFI application may affect the boot process."

		if ! confirm_action "Do you want to overwrite the existing file?"; then
			info "Existing file preserved. Deployment skipped."
			return 2
		fi

		# Back up the existing destination before replacement.
		timestamp="$(date -u +%Y%m%dT%H%M%SZ)"
		backup="${destination}.backup.${timestamp}.$$"

		sudo cp -p -- "$destination" "$backup" || return 1

		sudo cmp -s -- "$destination" "$backup" || {
			error "Backup verification failed."
			return 1
		}

		info "Backup created: $backup"
	else
		# Require confirmation before creating a new EFI file.
		if ! confirm_action "Copy EFI application to ESP?"; then
			info "Deployment skipped."
			return 2
		fi
	fi

	# Create the selected destination directory.
	sudo install -d -m 0755 -- "$parent" || return 1

	# Recheck for symbolic links before writing.
	check_destination_path "$esp" "$relative" || return 1

	# Copy into a temporary file first.
	temp="${destination}.staging.$$"

	if sudo test -e "$temp" || sudo test -L "$temp"; then
		error "Temporary staging file already exists: $temp"
		return 1
	fi

	sudo install -m 0644 -T -- "$source" "$temp" || return 1

	# Verify the temporary copy before replacing the destination.
	if ! sudo cmp -s -- "$source" "$temp"; then
		error "Temporary file verification failed."
		sudo rm -f -- "$temp"
		return 1
	fi

	# Publish the verified file.
	sudo mv -f -T -- "$temp" "$destination" || return 1

	# Verify the final destination.
	sudo cmp -s -- "$source" "$destination" || {
		error "Final file verification failed."
		return 1
	}

	info "EFI application deployed successfully."
	info "Destination: $destination"

	if [[ -n "$backup" ]]; then
		info "Previous version: $backup"
	fi
}


# =============================================================================
# UEFI BOOT ENTRY CONFIGURATION
# =============================================================================

# Ask whether a new boot entry is desired and where it should appear.
configure_boot_entry() {
	local esp="$1"
	local relative="$2"
	local description choice priority
	local esp_source esp_dev disk part_num loader
	local before after new_num current_order new_order

	section "UEFI Boot Entry Configuration"

	if ! confirm_action "Do you want to create a new UEFI boot entry?"; then
		info "No new boot entry requested."
		return 0
	fi

	# Preconditions.
	[[ -d /sys/firmware/efi ]] || { error "System is not booted in UEFI mode."; return 1; }
	command -v efibootmgr >/dev/null 2>&1 || { error "efibootmgr is not installed."; return 1; }

	relative="${relative#/}"
	[[ -f "$esp/$relative" ]] || { error "EFI application not found: $esp/$relative"; return 1; }

	read -r -p "Boot entry description: " description
	[[ -n "$description" ]] || { error "Boot entry description cannot be empty."; return 1; }

	# Ask whether the new entry should be primary or appended.
	echo
	echo "[1] Set as primary boot option"
	echo "[2] Append to the end of BootOrder"
	read -r -p "Select boot priority [1/2]: " choice

	case "$choice" in
		1) priority="Primary" ;;
		2) priority="Additional" ;;
		*) error "Invalid boot priority selection."; return 1 ;;
	esac

	# Resolve the disk and partition number backing the ESP (sysfs handles sdX, nvmeXnYpZ and mmcblkXpY alike).
	esp_source="$(findmnt -n -o SOURCE --target "$esp")" || { error "Cannot resolve device for $esp."; return 1; }
	esp_dev="$(basename "$(readlink -f "$esp_source")")"
	part_num="$(cat "/sys/class/block/$esp_dev/partition" 2>/dev/null)"
	disk="/dev/$(lsblk -no PKNAME "/dev/$esp_dev" | head -n1)"

	[[ -n "$part_num" && "$disk" != "/dev/" ]] || {
		error "Cannot determine disk/partition for $esp_source."
		return 1
	}

	# Firmware expects a backslash-separated path relative to the ESP root.
	loader="\\${relative//\//\\}"

	section "Requested Boot Configuration"
	echo "ESP mount point:   $esp"
	echo "ESP device:        $disk (partition $part_num)"
	echo "EFI application:   $loader"
	echo "Entry description: $description"
	echo "Boot priority:     $priority"
	echo

	if ! confirm_action "Apply these changes to firmware NVRAM?"; then
		warn "Aborted. No firmware NVRAM changes have been applied."
		return 0
	fi

	# Snapshot existing entries and BootOrder before creating the new one.
	before="$(sudo efibootmgr | sed -n 's/^Boot\([0-9A-Fa-f]\{4\}\).*/\1/p')"
	current_order="$(sudo efibootmgr | awk '/^BootOrder:/ {print $2}')"

	# create-only adds the entry without touching BootOrder;
	# we set the order explicitly below for both cases.
	if ! sudo efibootmgr --create-only --disk "$disk" --part "$part_num" --loader "$loader" --label "$description" >/dev/null; then
		error "efibootmgr failed to create the boot entry."
		return 1
	fi

	# Identify the newly assigned BootXXXX number.
	after="$(sudo efibootmgr | sed -n 's/^Boot\([0-9A-Fa-f]\{4\}\).*/\1/p')"
	new_num="$(grep -vxF -f <(printf '%s\n' "$before") <<<"$after" | head -n1)"

	[[ -n "$new_num" ]] || { error "Could not identify the new boot entry number."; return 1; }
	info "Created Boot$new_num: $description"

	case "$priority" in
		Primary)    new_order="${new_num}${current_order:+,$current_order}" ;;
		Additional) new_order="${current_order:+$current_order,}${new_num}" ;;
	esac

	if ! sudo efibootmgr --bootorder "$new_order" >/dev/null; then
		error "Entry Boot$new_num created, but failed to update BootOrder."
		return 1
	fi

	info "BootOrder updated: $new_order"

	echo
	info "Current firmware boot entries:"
	sudo efibootmgr -v || true
}


# =============================================================================
# UEFI COMPONENT DEPLOYMENT
# =============================================================================

# Deploy the bundled signed UEFI Shell, startup script and bootkit to the ESP.
deploy_signed_shell() {
	section "Bring Your Own Signed UEFI Shell"

	require_tool findmnt || return 1
	require_tool mountpoint || return 1

	local script_dir="${SCRIPT_DIR:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}"
	local shell_src="$script_dir/Assets/Shell/Shell.efi"
	local nsh_src="$script_dir/Assets/Shell/startup.nsh"
	local bootkit_src="$BOOTKIT_DIR/Bootkit.efi"

	local default_shell_dir="EFI/Boot"
	local default_nsh_name="startup.nsh"
	local default_bootkit_dest="EFI/Boot/Bootkit.efi"

	local esp shell_dir nsh_name bootkit_dest f i
	local -a srcs dests

	# Check bundled assets

	for f in "$shell_src" "$nsh_src" "$bootkit_src"; do
		[[ -f "$f" ]] || { error "Missing asset: $f"; return 1; }
	done

	validate_efi_file "$shell_src" || return 1
	validate_efi_file "$bootkit_src" || return 1

	# Informational only: the firmware performs the real Secure Boot check.
	if command -v sbverify >/dev/null 2>&1; then
		if sbverify --list "$shell_src" >/dev/null 2>&1; then
			info "UEFI Shell Authenticode signature:"
			sbverify --list "$shell_src" | sed 's/^/    /'
		else
			warn "The bundled Shell is not signed. It will not boot with Secure Boot enabled."
		fi
	fi

	# Destinations

	esp="$(select_esp)" || return 1

	read -r -p "Shell directory on ESP [$default_shell_dir]: " shell_dir
	shell_dir="${shell_dir:-$default_shell_dir}"
	shell_dir="${shell_dir#/}"
	shell_dir="${shell_dir%/}"
	validate_esp_destination "$shell_dir/$(basename "$shell_src")" || return 1

	read -r -p "Startup script name [$default_nsh_name]: " nsh_name
	nsh_name="${nsh_name:-$default_nsh_name}"

	# shell_dir was already validated with Shell.efi; only check the file name.
	if [[ "$nsh_name" == */* || "$nsh_name" == .* || "$nsh_name" == *..* ]]; then
		error "Invalid script name: $nsh_name"
		return 1
	fi
	[[ "$nsh_name" == *.nsh ]] || nsh_name="$nsh_name.nsh"

	# The UEFI Shell only auto-runs startup.nsh (FAT is case-insensitive).
	if [[ "${nsh_name,,}" != "startup.nsh" ]]; then
		warn "The UEFI Shell only auto-runs 'startup.nsh'. '$nsh_name' will need to be launched manually."
	fi

	read -r -p "Bootkit destination on ESP [$default_bootkit_dest]: " bootkit_dest
	bootkit_dest="${bootkit_dest:-$default_bootkit_dest}"
	bootkit_dest="${bootkit_dest#/}"
	validate_esp_destination "$bootkit_dest" || return 1

	srcs=(  "$shell_src"                          "$nsh_src"             "$bootkit_src" )
	dests=( "$shell_dir/$(basename "$shell_src")" "$shell_dir/$nsh_name" "$bootkit_dest" )

	# Plan

	section "Deployment Plan"
	echo "ESP mount point: $esp"
	for i in "${!srcs[@]}"; do
		printf '  %-14s -> %s' "$(basename "${srcs[i]}")" "$esp/${dests[i]}"
		[[ -e "$esp/${dests[i]}" ]] && printf '  (will overwrite)'
		echo
	done
	echo

	if ! confirm_action "Copy these files to the ESP?"; then
		warn "Deployment declined. Nothing was copied."
		return 0
	fi

	# Copy

	for i in "${!srcs[@]}"; do
		sudo mkdir -p "$esp/$(dirname "${dests[i]}")" &&
		sudo cp -- "${srcs[i]}" "$esp/${dests[i]}" || {
			error "Failed to copy $(basename "${srcs[i]}") to $esp/${dests[i]}"
			return 1
		}
		info "Copied $(basename "${srcs[i]}") -> /${dests[i]}"
	done
	sync

	# Boot entry (points at the Shell)

	configure_boot_entry "$esp" "${dests[0]}"
}

# Deploy the bundled custom UEFI PE loader and bootkit to the ESP.
deploy_custom_pe_loader() {
	section "Bring Your Own Custom UEFI PE Loader"

	require_tool findmnt || return 1
	require_tool mountpoint || return 1
	require_tool sha256sum || return 1

	local script_dir="${SCRIPT_DIR:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}"
	local loader_src="$script_dir/Assets/Loader/Loader.efi"
	local bootkit_src="$BOOTKIT_DIR/Bootkit.efi"

	local default_loader_dest="EFI/Boot/Loader.efi"
	local default_bootkit_dest="EFI/Boot/Bootkit.efi"

	local esp loader_dest bootkit_dest f i
	local -a srcs dests

	# Check bundled assets

	for f in "$loader_src" "$bootkit_src"; do
		[[ -f "$f" ]] || { error "Missing asset: $f"; return 1; }
		validate_efi_file "$f" || return 1
	done

	info "Bundled assets SHA-256:"
	sha256sum "$loader_src" "$bootkit_src" | sed 's/^/    /'

	# Destinations

	esp="$(select_esp)" || return 1

	read -r -p "Loader destination on ESP [$default_loader_dest]: " loader_dest
	loader_dest="${loader_dest:-$default_loader_dest}"
	loader_dest="${loader_dest#/}"
	validate_esp_destination "$loader_dest" || return 1

	read -r -p "Bootkit destination on ESP [$default_bootkit_dest]: " bootkit_dest
	bootkit_dest="${bootkit_dest:-$default_bootkit_dest}"
	bootkit_dest="${bootkit_dest#/}"
	validate_esp_destination "$bootkit_dest" || return 1

	if [[ "$loader_dest" == "$bootkit_dest" ]]; then
		error "Loader and bootkit cannot share the same destination."
		return 1
	fi

	srcs=(  "$loader_src"  "$bootkit_src" )
	dests=( "$loader_dest" "$bootkit_dest" )

	# Plan

	section "Deployment Plan"
	echo "ESP mount point: $esp"
	for i in "${!srcs[@]}"; do
		printf '  %-14s -> %s' "$(basename "${srcs[i]}")" "$esp/${dests[i]}"
		[[ -e "$esp/${dests[i]}" ]] && printf '  (will overwrite)'
		echo
	done
	echo

	if ! confirm_action "Copy these files to the ESP?"; then
		warn "Deployment declined. Nothing was copied."
		return 0
	fi

	# Copy

	for i in "${!srcs[@]}"; do
		sudo mkdir -p "$esp/$(dirname "${dests[i]}")" &&
		sudo cp -- "${srcs[i]}" "$esp/${dests[i]}" || {
			error "Failed to copy $(basename "${srcs[i]}") to $esp/${dests[i]}"
			return 1
		}
		info "Copied $(basename "${srcs[i]}") -> /${dests[i]}"
	done
	sync

	# Boot entry (points at the loader)

	configure_boot_entry "$esp" "$loader_dest"
}


# =============================================================================
# KERNEL MODULE MANAGEMENT
# =============================================================================


# Check kernel module signature status, validate the X.509 certificate, sign the module and verify the resulting signature.
sign_kernel_module() {
	section "Kernel Module Signing"

	require_tool modinfo || return 1
	require_tool openssl || return 1

	local module name signer vermagic
	local sign_tool="/usr/src/linux-headers-$(uname -r)/scripts/sign-file"
	local cert_name cert key

	read -r -p "Kernel module (.ko) path: " module

	[[ -f "$module" && "$module" == *.ko ]] || {
		error "Invalid kernel module: $module"
		return 1
	}

	name="$(modinfo -F name "$module")" || return 1
	signer="$(modinfo -F signer "$module")" || return 1
	vermagic="$(modinfo -F vermagic "$module")" || return 1

	info "Module: $name"
	info "Kernel: $(uname -r)"
	info "Vermagic: $vermagic"

	if [[ -n "$signer" ]]; then
		warn "Module is already signed by: $signer"
		warn "Signing again will append another signature."
		return 1
	else
		warn "Module is currently unsigned."
	fi

	[[ -x "$sign_tool" ]] || {
		error "Kernel signing utility not found: $sign_tool"
		error "Install the matching Linux kernel headers."
		return 1
	}

	info "Kernel signing utility available: $sign_tool"

	read -r -p "Certificate name: " cert_name
	validate_certificate_name "$cert_name" || return 1

	cert="$CERT_DIR/$cert_name.crt"
	key="$CERT_DIR/$cert_name.key"

	[[ -f "$cert" ]] || {
		error "Certificate not found: $cert"
		return 1
	}

	[[ -f "$key" ]] || {
		error "Private key not found: $key"
		return 1
	}

	openssl x509 -in "$cert" -noout -subject -issuer -dates -fingerprint -sha256 || return 1

	openssl x509 -in "$cert" -checkend 0 -noout || {
		error "Certificate has expired or is not currently valid."
		return 1
	}

	openssl pkey -in "$key" -noout || {
		error "Unable to read the private key."
		return 1
	}

	local cert_pub key_pub

	cert_pub="$(openssl x509 -in "$cert" -pubkey -noout)" || return 1
	key_pub="$(openssl pkey -in "$key" -pubout)" || return 1

	[[ "$cert_pub" == "$key_pub" ]] || {
		error "Certificate and private key do not match."
		return 1
	}

	info "Certificate and private key validated successfully."

	info "Signing kernel module: $module"

	"$sign_tool" sha256 "$key" "$cert" "$module" || {
		error "Kernel module signing failed."
		return 1
	}

	signer="$(modinfo -F signer "$module")" || return 1

	[[ -n "$signer" ]] || {
		error "Signature verification failed: no signer detected."
		return 1
	}

	info "Kernel module signed successfully."
	info "Signer: $signer"
	info "Signature algorithm: $(modinfo -F sig_hashalgo "$module")"
	info "Signature key: $(modinfo -F sig_key "$module")"

	return 0
}

# Install a signed kernel module into the current kernel module tree.
install_signed_kernel_module() {
	section "Install Signed Kernel Module"

	require_tool modinfo || return 1
	require_tool depmod || return 1
	require_tool install || return 1

	local module name destination signer

	read -r -p "Signed kernel module (.ko) path: " module

	[[ -f "$module" && "$module" == *.ko ]] || {
		error "Invalid kernel module: $module"
		return 1
	}

	name="$(modinfo -F name "$module")" || return 1
	signer="$(modinfo -F signer "$module")" || return 1

	[[ -n "$name" && "$name" =~ ^[a-zA-Z0-9_-]+$ ]] || {
		error "Invalid module name."
		return 1
	}

	[[ -n "$signer" ]] || {
		error "Module has no signature metadata."
		return 1
	}

	destination="/lib/modules/$(uname -r)/extra/${name}.ko"

	info "Module:      $name"
	info "Signer:      $signer"
	info "Destination: $destination"

	warn "Signature metadata alone does not prove kernel trust."

	confirm_action "Install this module?" || return 0

	sudo install -d -m 0755 "/lib/modules/$(uname -r)/extra"
	sudo install -m 0644 -- "$module" "$destination"
	sudo depmod -a

	info "Kernel module installed successfully."
	info "Module dependency database updated."
}


# Configure automatic kernel module loading at boot.
configure_kernel_module_autoload() {

	info "Configuring automatic load at boot"

	# systemd-modules-load reads *.conf files from /etc/modules-load.d/ at boot and loads each listed module name via modprobe before userspace starts.

	local MODULE_NAME MODULE_CONF_FILE

	read -r -p "Kernel module name: " MODULE_NAME

	[[ "$MODULE_NAME" =~ ^[a-zA-Z0-9_-]+$ ]] || {
		error "Invalid kernel module name."
		return 1
	}

	MODULE_CONF_FILE="/etc/modules-load.d/${MODULE_NAME}.conf"

	info "Module: $MODULE_NAME"
	info "Configuration file: $MODULE_CONF_FILE"

	sudo tee "$MODULE_CONF_FILE" > /dev/null <<EOF
# LKM
# Module loaded at boot by systemd-modules-load.service
${MODULE_NAME}
EOF

	info "Created $MODULE_CONF_FILE"

	# Also append to /etc/modules as a fallback for non-systemd init systems
	if ! grep -qx "$MODULE_NAME" /etc/modules 2>/dev/null; then
		printf '%s\n' "$MODULE_NAME" | sudo tee -a /etc/modules > /dev/null
		info "Appended to: /etc/modules"
	else
		info "Already present in /etc/modules, skipping"
	fi

}

# Verify whether a kernel module is installed and currently loaded.
verify_kernel_module_status() {
	section "Verify Kernel Module Status"

	require_tool modinfo || return 1
	require_tool lsmod || return 1

	local name

	read -r -p "Kernel module name: " name

	[[ "$name" =~ ^[a-zA-Z0-9_-]+$ ]] || {
		error "Invalid kernel module name."
		return 1
	}

	if modinfo "$name" >/dev/null 2>&1; then
		info "Module found in kernel module tree."
		modinfo -n "$name"
	else
		warn "Module not found in kernel module tree."
	fi

	if lsmod | awk -v module="$name" 'NR > 1 && $1 == module {found=1} END {exit !found}'; then
		info "Module currently loaded."
	else
		warn "Module not listed as loaded."
	fi

	echo
	info "Recent module loading service logs:"

	journalctl -b -u systemd-modules-load.service --no-pager -n 20 || true
}


# =============================================================================
# MAIN MENU
# =============================================================================

# Display the main menu and execute the selected function.
menu() {
	local option

	while true; do
		clear

		cat <<'EOF'
================================================================
		UEFI Component Deployment Research Utility
================================================================

DEPENDENCIES
[1]  Install Requirements

CERTIFICATE MANAGEMENT
[2]  Generate Secure Boot Certificate
[3]  Sign EFI Application
[4]  Verify EFI Application Signature
[5]  List Enrolled MOK Certificates
[6]  Enroll Certificate into MOK Database

UEFI INFORMATION
[7]  Calculate EFI Binary Hash
[8]  Check Secure Boot Status
[9]  List UEFI Boot Entries

EFI SYSTEM PARTITION
[10] Mount EFI System Partition
[11] Unmount EFI System Partition

UEFI COMPONENT DEPLOYMENT
[12] Bring Your Own Signed UEFI Shell
[13] Bring Your Own Custom UEFI PE Loader

KERNEL MODULE MANAGEMENT
[14] Sign Kernel Module
[15] Install Signed Kernel Module
[16] Configure Kernel Module Autoload
[17] Verify Kernel Module Status

[0]  Exit

================================================================
EOF

		read -r -p "Select an option: " option

		# Execute the selected operation.
		case "$option" in
			1)  install_requirements || true; pause ;;
			2)  generate_certificate || true; pause ;;
			3)  sign_efi || true; pause ;;
			4)  verify_efi || true; pause ;;
			5)  list_mok_certificates || true; pause ;;
			6)  enroll_mok_certificate || true; pause ;;
			7)  calculate_efi_hash || true; pause ;;
			8)  check_secure_boot || true; pause ;;
			9)  list_boot_entries || true; pause ;;
			10) mount_esp || true; pause ;;
			11) unmount_esp || true; pause ;;
			12) deploy_signed_shell || true; pause ;;
			13) deploy_custom_pe_loader || true; pause ;;
			14) sign_kernel_module || true; pause ;;
			15) install_signed_kernel_module || true; pause ;;
			16) configure_kernel_module_autoload || true; pause ;;
			17) verify_kernel_module_status || true; pause ;;
			0)  info "Exiting."; exit 0 ;;
			*)  error "Invalid option."; pause ;;
		esac
	done
}

# Start the interactive utility.
menu
