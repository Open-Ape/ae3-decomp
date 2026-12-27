/* matching device: this file has options of its own (build.flags): the containers of the C++ library match only with
 * -fforce-addr and a higher limit for inline functions. */
#include <map>
#include <string>

extern "C" std::map<std::string, bool> valueInterface_commands;

/* Enters the commands of ValueInterface, which a script writes for func_name. */
extern "C" void valueInterface_fillCommands()
{
    valueInterface_commands["reqImm"] = valueInterface_commands["reqDst"] =
        valueInterface_commands["reqVelocity"] = valueInterface_commands["reqLim"] =
        valueInterface_commands["addSpring"] = valueInterface_commands["reqLoop"] =
        valueInterface_commands["addEvent"] = valueInterface_commands["watchRoller"] = true;
}
