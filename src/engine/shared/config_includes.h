// This file can be included several times.

#ifndef SET_CONFIG_DOMAIN
#error "SET_CONFIG_DOMAIN macro not defined"
#define SET_CONFIG_DOMAIN(CONFIGDOMAIN) ;
#endif

SET_CONFIG_DOMAIN(ConfigDomain::DDNET)
#include "config_variables.h"

SET_CONFIG_DOMAIN(ConfigDomain::TCLIENT)
#include "config_variables_tclient.h"

SET_CONFIG_DOMAIN(ConfigDomain::BESTCLIENT)
#include "config_variables_bestclient.h"

SET_CONFIG_DOMAIN(ConfigDomain::RANBI) // ranbi
#include "config_variables_ranbi.h"

SET_CONFIG_DOMAIN(ConfigDomain::DDFILEVIEWER)
MACRO_CONFIG_INT(ClDdfileViewerTeamRank, cl_ddfile_viewer_teamrank, 0, 0, 1, CFGFLAG_CLIENT | CFGFLAG_SAVE, "Prefer the team rank replay in the DDFile Viewer")
MACRO_CONFIG_INT(ClDdfileViewerSource, cl_ddfile_viewer_source, 0, 0, 3, CFGFLAG_CLIENT | CFGFLAG_SAVE, "Preferred Viewer source (0: automatic, 1: DDFile, 2: Local, 3: DDNet)")
MACRO_CONFIG_INT(ClDdfileViewerUseDdnet, cl_ddfile_viewer_use_ddnet, 1, 0, 1, CFGFLAG_CLIENT | CFGFLAG_SAVE, "Use the DDNet archive in Viewer")
MACRO_CONFIG_INT(ClDdfileViewerUseDdfile, cl_ddfile_viewer_use_ddfile, 1, 0, 1, CFGFLAG_CLIENT | CFGFLAG_SAVE, "Use the DDFile archive in Viewer")
