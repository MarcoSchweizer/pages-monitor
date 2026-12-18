// boot_check.h
#pragma once
#include "types.h"

/**
 * Run the boot checklist step by step (rendered on the display).
 * - Executes each step (Display, GPIO, Audio, Filesystem, WiFi, Time)
 * - Shows progress: pending / running / pass / fail per row
 * - Does not touch global state; returns the result instead
 *
 * @return Bitmask of all failed steps (ErrorFlag combination, NO_ERR = all passed)
 */
ErrorCode bootCheckRun();
