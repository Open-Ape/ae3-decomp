/* matching device: -fno-exceptions -fforce-addr -finline-limit=400 */
#include <map>
#include <string>
extern "C" std::map<std::string, bool> D_00699D28;

/* Sets the named entries of the table to true. */
extern "C" void func_003897A4()
{
    D_00699D28["reqImm"] = D_00699D28["reqDst"] = D_00699D28["reqVelocity"] = D_00699D28["reqLim"] =
        D_00699D28["addSpring"] = D_00699D28["reqLoop"] = D_00699D28["addEvent"] = D_00699D28["watchRoller"] = true;
}
