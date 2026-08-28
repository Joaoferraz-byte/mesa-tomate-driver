#include "mtm1106-parser.h"

int mtm1106_pressure_from_raw(int raw_pressure,
                              const struct mtm1106_pressure_config *config)
{
    int calibrated = (config->baseline - raw_pressure) * config->gain;
    if (calibrated < 0)
        return 0;
    if (calibrated > config->max_pressure)
        return config->max_pressure;
    return calibrated;
}

bool mtm1106_contact_is_active(
    int raw_pressure, bool pen_in_area, bool was_touching,
    const struct mtm1106_pressure_config *config)
{
    if (!pen_in_area)
        return false;

    /*
     * The T501 reports height/pressure on an inverse scale. Use hysteresis:
     * a new contact needs the configured contact threshold, while an existing
     * contact is held until it falls below the slightly lower release
     * threshold. This removes the repeated residual-pressure frames seen
     * while the pen is leaving the sensor range without weakening real
     * contact after it has started.
     */
    int threshold = was_touching ? config->release_threshold
                                 : config->contact_threshold;
    return mtm1106_pressure_from_raw(raw_pressure, config) >= threshold;
}

int mtm1106_report_pressure(
    int raw_pressure, bool pen_in_area, bool touching,
    const struct mtm1106_pressure_config *config)
{
    if (!pen_in_area || !touching)
        return 0;
    return mtm1106_pressure_from_raw(raw_pressure, config);
}
