/*
 * SSDT-ALIBFix.dsl (Rev 3) — ThinkBook 16p 2025 (G6 ADR)
 *
 * History:
 *   Rev 2 (112 B): Returned Zero unconditionally under _OSI ("Darwin"), while forwarding
 *                  all calls to \_SB.XLIB (Arg0, Arg1) on non-Darwin OSes (Windows S0ix).
 *                  However, blocking Arg0 == 0x0C also blocked AMD DPTCi thermal/power
 *                  limits (EC0.SALB -> \_SB.ALIB (0x0C, ABBF)), preventing Lenovo DYTC
 *                  battery-saver (70 C / 45 W) and WMAE Custom Mode limits from reaching
 *                  the AMD SMU.
 *   Rev 3:         Under _OSI ("Darwin"), pass through ONLY Arg0 == 0x0C (AMD DPTCi ->
 *                  \_SB.XLIB -> A032 -> A018, guarded by BIOS mutex \_SB.AM00, zero PCIe/
 *                  dGPU side effects) and keep Return (Zero) for all other function codes.
 *                  Non-Darwin OSes (Windows/Linux) continue to forward all calls verbatim.
 *
 * Requires OpenCore ACPI Patch (TableSignature = SSDT):
 *   Find:    144751414C4942  (Method ALIB in OEM CB-01 SSDT-1)
 *   Replace: 144751584C4942  (Method XLIB)
 */
DefinitionBlock ("", "SSDT", 2, "NULMTH", "ALIBFIX ", 0x00000003)
{
    External (\_SB_.XLIB, MethodObj)    // 2 Arguments

    Scope (\_SB)
    {
        Method (ALIB, 2, NotSerialized)
        {
            If (_OSI ("Darwin"))
            {
                If ((Arg0 != 0x0C))
                {
                    Return (Zero)
                }
            }

            If (CondRefOf (\_SB.XLIB))
            {
                Return (\_SB.XLIB (Arg0, Arg1))
            }

            Return (Zero)
        }
    }
}
