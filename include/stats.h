#pragma once
#include <stdint.h>

typedef struct {
	uint32_t steps_counter;
	uint32_t death_counter;

	uint32_t rocks_mined;
	uint32_t trees_mined;
	uint32_t healbox_taken;
	uint32_t monsters_killed;
	uint32_t monsters_spared;

	uint32_t damage_counter;
	uint32_t max_damage;

	uint32_t hurt_counter;
	uint32_t max_hurted;

	uint32_t total_realtime_played_seconds;
	uint32_t level_speedrun_record_seconds;
	uint32_t max_level_depth;

	


} Stats;

Stats get_empty_stats();