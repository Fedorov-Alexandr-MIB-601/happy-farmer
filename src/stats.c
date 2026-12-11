#include "stats.h"

Stats get_empty_stats() {
	Stats stats;
	stats.steps_counter = 0;
	stats.death_counter = 0;

	stats.rocks_mined = 0;
	stats.trees_mined = 0;
	stats.healbox_taken = 0;
	stats.monsters_killed = 0;
	stats.monsters_spared = 0;

	stats.damage_counter = 0;
	stats.max_damage = 0;

	stats.hurt_counter = 0;
	stats.max_hurted = 0;

	stats.total_realtime_played_seconds = 0;
	stats.level_speedrun_record_seconds = -1;
	stats.max_level_depth = 0;

	return stats;
}