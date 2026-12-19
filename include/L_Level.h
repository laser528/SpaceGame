#pragma once
#include "simple_logger.h"
#include "gfc_primitives.h"

#include "L_Entity.h"
#include "L_Structure.h"
#include "L_Enemy.h"

int level_load_from_file(const char* filename);

int free_level();