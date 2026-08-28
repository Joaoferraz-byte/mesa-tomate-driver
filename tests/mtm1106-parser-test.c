#include "../src/mtm1106-parser.h"

#include <assert.h>
#include <stdio.h>

static const struct mtm1106_pressure_config default_config = {
    .baseline = 1740,
    .gain = 2,
    .max_pressure = 2047,
    .contact_threshold = 500,
    .release_threshold = 400,
};

static void test_residual_hover_frame_is_not_contact(void)
{
    /* User-observed transition: raw 1550 becomes normalized pressure 380. */
    assert(mtm1106_pressure_from_raw(1550, &default_config) == 380);
    assert(!mtm1106_contact_is_active(1550, true, false, &default_config));
    assert(!mtm1106_contact_is_active(1550, true, true, &default_config));
    assert(mtm1106_report_pressure(1550, true, false, &default_config) == 0);
}

static void test_contact_and_release_hysteresis(void)
{
    assert(mtm1106_contact_is_active(1490, true, false, &default_config));
    assert(mtm1106_report_pressure(1490, true, true, &default_config) == 500);

    /* A real contact remains active inside the hysteresis band. */
    assert(mtm1106_contact_is_active(1500, true, true, &default_config));
    assert(mtm1106_report_pressure(1500, true, true, &default_config) == 480);

    /* Releasing below the 400-unit release threshold ends contact. */
    assert(!mtm1106_contact_is_active(1541, true, true, &default_config));
}

static void test_out_of_area_forces_hover_state(void)
{
    assert(!mtm1106_contact_is_active(1200, false, false, &default_config));
    assert(!mtm1106_contact_is_active(1200, false, true, &default_config));
    assert(mtm1106_report_pressure(1200, false, true, &default_config) == 0);
}

static void test_pressure_saturates_at_device_maximum(void)
{
    assert(mtm1106_pressure_from_raw(500, &default_config) == 2047);
    assert(mtm1106_pressure_from_raw(1800, &default_config) == 0);
}

int main(void)
{
    test_residual_hover_frame_is_not_contact();
    test_contact_and_release_hysteresis();
    test_out_of_area_forces_hover_state();
    test_pressure_saturates_at_device_maximum();
    puts("mtm1106 parser tests: ok");
    return 0;
}
