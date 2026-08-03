# Talk


## Proposal Title

Breaking the Modern Boot Chain on Windows and Linux: Exploiting UEFI Internals

---

## Session Type

Talk

---

## Track

Breaking Ground

---

## Tags

UEFI, Firmware Security, Bootkits, Secure Boot Bypass, Reverse Engineering, CVE Analysis, Boot Chain Exploitation, Pre-OS Code Execution

---

## Abstract

Modern operating systems rely on UEFI firmware as the root of trust for the entire boot chain. Secure Boot, signed bootloaders, and kernel protections are all built on the assumption that this layer cannot be modified once the platform is properly configured. But what happens when that assumption fails? In recent years, vulnerabilities in bootloaders, leaked signing keys, and logic flaws in trusted components have shown that the UEFI attack surface is far larger than most security professionals realize. Once firmware is compromised, traditional security controls stop mattering - code executes before the operating system starts, before EDR loads, and before most protections even exist.

In this talk, we take real vulnerabilities in trusted boot components and follow them all the way through. We reverse known CVEs in signed EFI binaries and turn them into reliable exploitation primitives, then build on top of those primitives to gain execution before the OS starts, manipulate the boot flow, and bypass protections on both Windows and Linux systems. The focus is on how these pieces connect in practice and how control is established during the earliest stages of the boot process.

Everything is backed by demos that walk through the full attack chain, from reversing a vulnerable component to abusing it in a real scenario and ultimately deploying a persistent bootkit before the system has a chance to defend itself. All the material will be shared after the talk, including malware, exploits, and lab setups, so attendees can reproduce the workflow and study it in detail - including exploitation techniques that are not publicly documented.

---

## Description

Hi everyone,

I'd like to give you a clearer picture of what this talk is about and where it comes from. The outline already shows the structure, but what really matters here is the amount of practical work behind it.

After my previous work on UEFI bootkits - including a full bootkit presented at DEF CON 33, inspired by real-world threats like BlackLotus - I spent the past year focusing on something that is still largely missing in the public domain: how to actually perform vulnerability research and exploitation on UEFI components in a way that is reproducible and makes sense end to end.

That work evolved into a series of projects centered around real-world vulnerabilities in the boot chain. I analyzed multiple CVEs affecting UEFI applications and bootloaders, reversed the vulnerable binaries, and turned them into working exploits. From there, the focus naturally shifted to what is usually missing: how to go from a vulnerability to a reliable exploitation primitive, and how to use that primitive under real boot conditions.

A significant part of the research focuses on areas where there is almost no public documentation, particularly on the practical side of exploitation. This includes working with memory and pointer corruption in UEFI contexts, understanding how boot-time data structures can be manipulated, and abusing NVRAM variables (including variable shadowing) to influence execution flow. In parallel, I looked into vulnerabilities in custom PE loaders used during the boot process, where subtle flaws in trusted components can lead to early execution. Bringing these pieces together, the work explores how real vulnerabilities in signed EFI binaries can be transformed into usable primitives and then applied under real boot conditions to move from initial access to control over the boot process, including bypassing protections such as Secure Boot and Linux kernel lockdown.

The talk is built around this workflow. Rather than presenting isolated techniques, the session follows a complete path from vulnerability to impact. Starting from a vulnerable EFI binary, we derive a usable primitive, apply it to manipulate the boot process, and ultimately gain execution at a stage where traditional security controls are not yet in place.

To make this concrete, the session includes several demonstrations that mirror the research process. You'll see how a vulnerable component is analyzed in a debugging environment, how an exploitation primitive is extracted, and how it is then applied in a real scenario to modify the boot flow and achieve code execution before the operating system starts. The final part of the talk demonstrates a full attack chain, combining these techniques to deploy a persistent boot-level implant on both Windows and Linux systems.

All demonstrations are based on reproducible setups built around lab environments and custom tooling developed during the research. The supporting material - including source code, exploits, and technical documentation - will be released after the talk so the workflow can be studied and reproduced in detail.

And if it helps during the review process, I would be happy to walk through parts of the research live, demonstrating how these techniques are applied in practice to bypass boot protections and modify the boot flow on both Windows and Linux systems, feel free to reach out if that would be useful.

---

## Duration

45 minutes

---

## Session Image

---

## Supporting Files

01_Detailed_Outline.txt, 02_Confidential_Projects.txt

---

# Talk Teaser

Exploiting UEFI to modify the Windows and Linux boot flow. From CVEs to exploitation primitives to bootkit deployment, achieving early code execution before the OS starts and fully compromising the operating system.

---

