# Apple XNU Secure Device Tree research

## Scope and source revision

This note describes the private in-memory device-tree representation consumed
by the upstream XNU source checked out for this project:

- Repository: https://github.com/apple-oss-distributions/xnu
- Revision: `xnu-12377.1.9`
- Header: `pexpert/pexpert/device_tree.h`
- Parser: `pexpert/gen/device_tree.c`
- ARM platform handoff: `pexpert/arm/pe_init.c`
- ARM64 boot arguments: `pexpert/pexpert/arm64/boot.h`

The Apple source is licensed under the Apple Public Source License 2.0.
This project documents the interface and independently develops any
conversion code; it does not copy XNU implementation source into this tree.

## Important distinction: Linux FDT is not XNU SecureDT

The Moto G60 firmware DTB is a standard Flattened Devicetree (FDT):
a big-endian header, reservation map, tokenized structure block and property
name strings block.

XNU's `SecureDTInit()` does not accept that FDT encoding directly. It accepts
a pointer to an Apple-specific serialized tree in memory. Passing the Motorola
FDT blob directly to `SecureDTInit()` would cause XNU to interpret the FDT
header bytes as Apple node counters and is not a valid conversion.

## Apple node representation

In the inspected XNU revision, `pexpert/pexpert/device_tree.h` defines:

- `DeviceTreeNode`: two 32-bit fields, `nProperties` and `nChildren`.
- `DeviceTreeNodeProperty`: a fixed 32-byte NUL-terminated property name
  followed by a 32-bit property-value length.
- Property value bytes immediately follow the property header.
- Property records are padded to the next four-byte boundary.
- After all properties of a node, its child nodes are serialized recursively.

Conceptually, a node is encoded as:

```text
u32 nProperties
u32 nChildren
repeat nProperties times:
    char name[32]
    u32 value_length
    byte value[value_length]
    padding bytes to 4-byte alignment
repeat nChildren times:
    serialized child node
```

There is no FDT token stream, no FDT strings block, and no explicit byte length
stored on each node. A consumer determines the next property and child
positions by walking the counts and aligning each property record.

XNU's `next_prop_region()` advances by the property header plus value length,
then rounds the address down to the next four-byte boundary. Its tree-walking
routines skip the properties first and recursively skip each child subtree.

## Property and node names

The header defines a 32-byte property-name field, with a maximum property name
length of 31 characters plus the NUL terminator. Node lookup uses the node's
`name` property; the root and child hierarchy are represented by the serialized
node sequence and the `nChildren` counts.

The FDT node name and FDT property name therefore cannot simply be copied as
arbitrary-length strings. A converter must validate lengths, NUL termination,
and the fixed-size Apple name limit. The XNU header also defines a maximum
node-entry name length of 63 characters plus NUL. XNU locates entries by their
Apple `name` property, so a converter must emit that property consistently.

The serialized header fields are read directly as native `uint32_t` values by
XNU; there is no FDT-style big-endian decoding in `device_tree.c`. For the
little-endian ARM64 environment targeted here, the generated Apple tree must
use the byte order expected by that XNU build. This must be confirmed against
the actual target build and a known-good Apple-format tree before conversion.

## Boot handoff

In `pexpert/arm/pe_init.c`, the ARM platform expert obtains:

- `boot_args.deviceTreeP` as the device-tree base pointer
- `boot_args.deviceTreeLength` as the accessible byte length

It stores these in `PE_state.deviceTreeHead` and
`PE_state.deviceTreeSize`, then calls:

```c
SecureDTInit(PE_state.deviceTreeHead, PE_state.deviceTreeSize);
```

The ARM64 `boot_args` definition in this revision also contains memory
base/size fields, video information, machine type, command line, boot flags,
and actual memory size. This is an Apple-specific kernel handoff structure,
not the Android/Linux boot protocol used by the Moto G60 firmware.

## Platform Expert expectations observed in XNU

The selected revision's `pexpert/arm/pe_identify_machine.c` demonstrates why
binary conversion alone is insufficient. Its generic ARM code searches for
Apple-style entries/properties including:

- `/cpus`, with child CPU entries whose `state` property is `running`;
- `timebase-frequency`, `bus-frequency`, `memory-frequency`,
  `peripheral-frequency`, `fixed-frequency`, and `clock-frequency` on CPU
  entries when available;
- an `arm-io` entry with `device_type` and `ranges` properties;
- an interrupt-controller entry marked with `interrupt-controller = "master"`;
- a timer entry marked with `device_type = "timer"`.

The Moto G60 FDT currently shows standard Linux bindings such as
`compatible = "arm,gic-v3"` and `compatible = "arm,armv8-timer"`. Those
are not automatically equivalent to the Apple PE properties above. We must
trace the selected XNU configuration and provide explicit, evidence-based
platform data rather than blindly renaming nodes or fabricating property
values.

A future bootloader would need to construct the exact boot arguments expected
by the selected XNU build and provide a valid Apple-format tree at the address
and size supplied in those arguments. Merely producing an Apple-format tree
does not satisfy the rest of the ARM64 boot contract.

## Implications for the hanoip FDT parser

The new C FDT parser is deliberately a separate first stage. A future
FDT-to-SecureDT converter should be a separate module with its own tests.

Before implementing that converter, we must:

1. Finish testing the FDT parser against the locally extracted Motorola DTB.
2. Identify the exact XNU configuration and platform-expert assumptions for
   this target revision.
3. Determine required Apple tree nodes and properties from the XNU code paths
   actually used during early boot.
4. Define explicit mappings for node names, property names, values, address
   cells, interrupt descriptions, phandles, and reserved-memory information.
5. Validate every generated property and subtree boundary before calling
   `SecureDTInit()`.

A mechanical FDT-to-Apple binary rewrite is not sufficient. FDT properties
describe hardware using bindings and references; XNU's platform code expects
Apple's own tree layout and platform-specific property conventions.

## Current status

- Standard FDT header validator: implemented.
- Bounded FDT token/property/reservation parser: implemented; host tests added,
  but must be run in the developer's Termux checkout.
- Apple SecureDT structure: researched from the selected upstream XNU source.
- FDT-to-SecureDT converter: not implemented.
- Apple boot-argument handoff for hanoip: not implemented.
- XNU boot on Moto G60: not demonstrated.

## Primary source files

- [XNU device_tree.h at xnu-12377.1.9](https://github.com/apple-oss-distributions/xnu/blob/xnu-12377.1.9/pexpert/pexpert/device_tree.h)
- [XNU device_tree.c at xnu-12377.1.9](https://github.com/apple-oss-distributions/xnu/blob/xnu-12377.1.9/pexpert/gen/device_tree.c)
- [XNU ARM pe_init.c at xnu-12377.1.9](https://github.com/apple-oss-distributions/xnu/blob/xnu-12377.1.9/pexpert/arm/pe_init.c)
- [XNU ARM64 boot.h at xnu-12377.1.9](https://github.com/apple-oss-distributions/xnu/blob/xnu-12377.1.9/pexpert/pexpert/arm64/boot.h)
