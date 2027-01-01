/*
 * SSDT-TPDD-Fix.dsl — ThinkBook 16p 2025 (G6 ADR) Warm-Reboot I2C Touchpad Fallback
 *
 * Root cause (verified from live DSDT.aml):
 *   \_SB.I2CA.TPDD._STA / _INI / _CRS / _DSM all branch on BIOS NVS byte \TPTY
 *   (OperationRegion LFCN @ 0xB9DD7298, offset 0x84; 0x02 = SYNA2BA6 @ I2C 0x2C).
 *   When Lenovo UEFI POST misses the touchpad on warm reboot, BIOS writes \TPTY = 0,
 *   causing TPDD._STA to return 0 and VoodooI2CHID to never attach across consecutive
 *   warm reboots until cold power-off.
 *
 * Design:
 *   - Pure macOS (_OSI ("Darwin")) fallback device \_SB.I2CA.TPDF.
 *   - Zero DSDT binary renames; zero mutation of \LFCN / \TPTY NVS memory; 100% inert on Windows.
 *   - On normal boots (\TPTY != 0): TPDF._STA returns 0 (completely dormant; OEM TPDD runs).
 *   - On warm-reboot miss (\TPTY == 0): TPDF._STA performs a one-shot OEM \_SB.I2CA.RSET()
 *     + \_SB.I2CA._PS0() reset and returns 0x0F with exact SYNA2BA6 resources
 *     (I2C0 0x2C @ 400 kHz, \_SB.GPIO Pin 0x12, HID descriptor reg 0x20).
 */
DefinitionBlock ("", "SSDT", 2, "ZPSS  ", "TPDDFIX ", 0x00001000)
{
    External (\TPTY, FieldUnitObj)
    External (\_SB_.I2CA, DeviceObj)
    External (\_SB_.I2CA.RSET, MethodObj)    // 0 Arguments
    External (\_SB_.I2CA._PS0, MethodObj)    // 0 Arguments

    Scope (\_SB.I2CA)
    {
        Device (TPDF)
        {
            Name (_HID, "SYNA2BA6")
            Name (_CID, "PNP0C50")
            Name (_SUB, "SYNA0001")
            Name (RSTD, Zero)

            Method (_STA, 0, NotSerialized)
            {
                If (_OSI ("Darwin"))
                {
                    If ((\TPTY == Zero))
                    {
                        If ((RSTD == Zero))
                        {
                            Store (One, RSTD)
                            If (CondRefOf (\_SB.I2CA.RSET))
                            {
                                \_SB.I2CA.RSET ()
                            }
                            If (CondRefOf (\_SB.I2CA._PS0))
                            {
                                \_SB.I2CA._PS0 ()
                            }
                        }

                        Return (0x0F)
                    }
                }

                Return (Zero)
            }

            Method (_CRS, 0, NotSerialized)
            {
                Return (ResourceTemplate ()
                {
                    I2cSerialBusV2 (0x002C, ControllerInitiated, 0x00061A80,
                        AddressingMode7Bit, "\\_SB.I2CA",
                        0x00, ResourceConsumer, , Exclusive,
                        )
                    GpioInt (Level, ActiveLow, ExclusiveAndWake, PullUp, 0x0000,
                        "\\_SB.GPIO", 0x00, ResourceConsumer, ,
                        )
                        {   // Pin list
                            0x0012
                        }
                })
            }

            Method (_DSM, 4, Serialized)
            {
                If ((Arg0 == ToUUID ("3cdff6f7-4267-4555-ad05-b30a3d8938de")))
                {
                    If ((Arg2 == Zero))
                    {
                        If ((Arg1 == One))
                        {
                            Return (Buffer (One)
                            {
                                0x03
                            })
                        }
                    }

                    If ((Arg2 == One))
                    {
                        Return (0x20)
                    }
                }

                Return (Buffer (One)
                {
                    0x00
                })
            }
        }
    }
}
