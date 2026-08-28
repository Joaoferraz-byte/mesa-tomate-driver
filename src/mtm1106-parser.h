#ifndef MTM1106_PARSER_H
#define MTM1106_PARSER_H

#include <stdbool.h>

struct mtm1106_pressure_config {
    int baseline;
    int gain;
    int max_pressure;
    int contact_threshold;
    int release_threshold;
};

int mtm1106_pressure_from_raw(int raw_pressure,
                              const struct mtm1106_pressure_config *config);

bool mtm1106_contact_is_active(
    int raw_pressure, bool pen_in_area, bool was_touching,
    const struct mtm1106_pressure_config *config);

int mtm1106_report_pressure(
    int raw_pressure, bool pen_in_area, bool touching,
    const struct mtm1106_pressure_config *config);

#endif
