# Black Hat Europe 2026 - Media & Marketing Opportunities

## Name:

Alejandro Vazquez Vazquez

## Preferred email contact:

@protonmail.com

## Role at Black Hat Europe 2026:

Briefings Speaker

## Presentation title:

Breaking Linux Boot Trust: A UEFI Bootkit Across Shim, GRUB, and the Kernel

## Media & marketing participation:

- Willing to speak to press prior to the show
- Willing to speak to press during the show
- Willing to speak to Dark Reading for preview coverage prior to the show
- Willing to participate in promotional content (blog posts, videos, podcasts, quotes for marketing materials)

## Company press/marketing policy:

I am presenting independently, not on behalf of an employer, so no corporate press or marketing approval process applies. I can coordinate media and promotional opportunities directly.

## Team members to include on correspondence:

No

## Key highlight for media / marketing:

This talk presents the first complete, fully functional UEFI bootkit for Linux. It compromises the system at the firmware level - before the operating system even starts - by hooking and patching every stage of the boot chain (Shim, GRUB, and the kernel) entirely in memory. The result: unsigned kernel code runs on fully updated Linux systems with Secure Boot enabled, invisible to traditional endpoint security. Linux UEFI bootkits have lagged years behind their Windows counterparts despite Linux powering most of the world's cloud and server infrastructure; this is the first public reference implementation of the full attack chain. All source code and multiple kernel rootkits are released open-source so defenders can study, reproduce, and detect these threats.

## Demo component:

Yes. The talk includes four demonstrations, played as pre-recorded video:

1) Development environment and tooling: the setup for building modern UEFI bootkits, plus a support tool that, for any given target kernel, automatically identifies the exact functions that need to be hooked across the boot chain - turning days of manual reverse engineering into an automated step.

2) The bootkit: hooking and patching each stage of the boot chain in memory - UEFI Boot Services, Shim signature-verification bypass, GRUB kernel-loading interception, interception of the kernel decompression routine, and in-memory patching of the decompressed kernel - bypassing kernel integrity checks so unsigned kernel code can run on a fully updated, Secure Boot-enabled Linux system.

3) The kernel rootkit: during boot the bootkit injects a malicious LKM that delivers rootkit capabilities out of the box - process, file, and network hiding - and acts as a loader for additional kernel modules and rootkits, giving the attacker a persistent, extensible foothold deep inside the kernel.

4) Full infection chain: a purpose-built infection tool that automates the entire end-to-end compromise - taking a clean, fully updated Secure Boot-enabled machine and turning it into a fully infected system with the bootkit and kernel rootkit deployed, in a single streamlined workflow. This is the piece that moves the research from a proof of concept to a practical, reproducible attack framework.
