#include "startup.h"
#include "cli.h"
#include "ResourceManager.h"
#include "NetworkServer.h"
#include "LogManager.h"

int startup(int /*argc*/, char* /*argv*/[], unsigned int ret_flags)
{
    int exitval = EXIT_SUCCESS;

    ResourceManager::get()->WaitForInitialization();

    if(ret_flags & RET_FLAG_START_GUI)
    {
        LOG_ERROR("[qtfree] GUI support was not built into this helper; start with --server");
        exitval = EXIT_FAILURE;
    }
    else
    {
        ResourceManager::get()->WaitForInitialization();

        if(ret_flags & RET_FLAG_START_SERVER)
        {
            NetworkServer* server = ResourceManager::get()->GetServer();

            if(server)
            {
                exitval = !server->GetOnline();
            }
            else
            {
                exitval = EXIT_FAILURE;
            }
        }
    }

    return exitval;
}
