"""Run the installed m2c with the US game's packed-name comparison idiom."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "toolchain/m2c"))
from m2c.arch_mips import MipseeArch
from m2c.asm_instruction import AsmInstruction, Register
from m2c.asm_pattern import AsmPattern, Replacement, make_pattern
from m2c.evaluate import fn_op
from m2c.instruction import Instruction
from m2c.main import main
from m2c.translate import as_type
from m2c.types import Type


class PackedNameEqual(AsmPattern):
    # m2c normalizes "nor d, zero, d" to "not d, d" before pattern matching.
    pattern = make_pattern("pceqw $d, $x, $y", "ppach $d, $zero, $d",
                           "not $d, $d", "sltiu $d, $d, 1")

    def match(self, matcher):
        match = matcher.try_match(self.pattern)
        if not match:
            return None
        # A branch can execute just the first instruction in its delay slot.
        previous = next((part for part in reversed(matcher.output)
                         if isinstance(part, Instruction)), None)
        if previous is not None and previous.has_delay_slot:
            return None
        if match.regs["y"] == Register("zero"):
            args = [match.regs[k] for k in ("d", "x")]
            return Replacement([AsmInstruction("eq128zero.fictive", args)], len(match.body))
        args = [match.regs[k] for k in ("d", "x", "y")]
        return Replacement([AsmInstruction("eq128.fictive", args)], len(match.body))


def packed_equal(args):
    values = [as_type(args.reg(i), Type.reg128(), silent=False) for i in (1, 2)]
    return fn_op("EQ128", values, Type.s32())


if __name__ == "__main__":
    MipseeArch.asm_patterns = [PackedNameEqual(), *MipseeArch.asm_patterns]
    MipseeArch.instrs_destination_first = {
        **MipseeArch.instrs_destination_first, "eq128.fictive": packed_equal,
        "eq128zero.fictive": lambda a: fn_op("EQ128_ZERO", [as_type(a.reg(1), Type.reg128(), silent=False)], Type.s32()),
    }
    main()
