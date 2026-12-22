# Graph Report - pi_pico_komorebi  (2026-12-22)

## Corpus Check
- 10 files · ~176,525 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 2941 nodes · 5736 edges · 205 communities (190 shown, 15 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 675 edges (avg confidence: 0.87)
- Token cost: 345,287 input · 0 output

## Community Hubs (Navigation)
- Cage CAD Builder
- Settings Page Script
- Cage Assembly Steps and Parts
- Guide Shot Builder
- Sky Vector Computation
- WiFi Portal Firmware
- Evening Schedule Spec
- Settings Page Phone Screenshots
- Settings Record Core
- Wiring Card and Breadboard
- Sky Spike Client
- Print Profiles and Plates
- IR Edit Screen
- Sky Client Interface
- Settings Page Guide
- Projector IR Screens
- Controls and Arduino Fakes
- Schedule Host Tests
- Host Test Suites
- Time Zone Conversion
- IR Record Screen
- Project Readme Overview
- Schedule Runtime
- Place Storage
- Schedule State Machine
- IR Replay Screen
- IR Profiles Model
- Time Zone Table Builder
- IR Checks Screen
- Annotation Sheet Drawing
- Komorebi Engine
- Sky Place Setting
- Tests Readme and Flash Script
- Projector Cage Design Review
- Assembly Picture Annotator
- Projector IR Checks
- Design Principles in Assembly
- Pico Serial Link
- Firmware Build and Flash
- Sky Spike Data Types
- Projector IR Readme and Screenshots
- Portal Host Tests
- Render and Config Headers
- Projector IR Tool Spec
- Settings Page Checks
- IR Sequence Model
- Inserts and Print Files
- IR Holder Renders
- Projector IR Decisions Log
- Dapple State
- Portal Save Validation
- Portal Core Types
- IR Build Screen
- Settings Page Look and Build Rules
- Settings Page Mock Lamp
- Enclosure Design Language
- Flash Storage and Save
- Sky Client Jobs
- Projector IR Control
- Cage Seams and Print Constraints
- Portal Form Fields
- Config Block Writer
- IR Profiles Screen
- IR Save Screen
- Wiring Diagram
- Fusion Script Routines
- Sky-Answering Lamp Model
- Renderer Architecture
- Lamp and WiFi Page Panels
- Sky Client Status
- Front Grill and Air Gaps
- Cage Front Grill Render
- Guide Shot Step Helpers
- Fusion Picture Workflow
- Settings Page Build Script
- Portal Closer Timer
- Portal Save Outcomes
- IR Profile Data and Codes
- Edit Screen Dialogs
- Cage Working Notes
- Sky Spike Jobs
- Portal State
- Schedule Start Reasons
- Weather Fields
- IR Tool Setup and Dependencies
- IR Tool and Spikes Overview
- Settings Page Firmware Rules
- Controls Host Tests
- Sky Spike Weather Fields
- Frame Pipeline Diagram
- Cage Top Render
- Cage Port End Render
- Encoder Parameters
- Schedule Resting Decisions
- Local Time Fields
- City Table Builder
- Exploded Enclosure Render
- Enclosure Rules and Workflow
- Buck Converter Fitted
- Portal Output Writer
- Graphify Project Rules
- Mood Button Diagram
- Cage Frames and Supports Notes
- Assembly Hero Render
- Controls Exploded View
- Frames Exploded View
- Terminal Block Exploded View
- Portal Network List
- Checks Screen Screenshot
- Blower Exploded View
- Frames Fitted Render
- Buck Cradle Before Render
- Wago Exploded View
- Top Plates Exploded View
- Cage Underside Render
- Profiles Screen Screenshot
- Zone Rule Parser
- Fritzing Breadboard Diagram
- Floor Exploded View
- Projector Fitted Render
- Projector Bay Before Render
- Terminal Splitter Render
- Terminal Bay Before Render
- Wago Fitted Render
- Top Fitted Render
- Front Grill Exploded View
- Cage Blower Render
- Cage Rules and Module Ports
- Edit Screen Screenshot
- Replay Ready Screenshot
- Build Screen Dialogs
- Install Confirm Dialog
- Blower and Port End Frame Steps
- Bench Assembly Steps
- Rear Assembly Render
- Controls Fitted Render
- Pico Exploded View
- Projector Exploded View
- Port End Before Render
- Buck Converter Exploded View
- Wago Before Render
- Underside Modules Exploded View
- Cage Bay Render
- Label Placement Geometry
- Place Info Record
- WiFi Credentials Record
- Zone Change Record
- Sky Vector Fields
- Host Test Runners
- Sky Spike Vector Fields
- Modules Assembly Step
- Floor Before Render
- Port End Fitted Render
- Port End Exploded View
- Top Before Render
- Grill Fitted Render
- Underside Modules Fitted Render
- Cage Front-Right Render
- Cage Rear-Left Render
- Cage WAGO Holder Render
- Top Plate Part Render
- Fade States
- Location Fields
- Offset Range Fields
- Offset Fields
- Build Done Screenshot
- Record Screen Screenshot
- Printed Holders Figure
- Blower Fitted Render
- Pico Fitted Render
- Pico Before Render
- Floor Fitted Render
- Frames Before Render
- Grill Before Render
- Modules Before Render
- Cage Buck Tray Render
- Buck Tray Part Render
- Blower Bracket Part Render
- Place Source Kinds
- Schedule Key Actions
- Sky Job States
- Sky Spike Job States
- End Frames Figure
- Floor Plates Figure
- Top Plates Figure
- Blower Before Render
- Controls Before Render
- Floor Plate Part Render
- Port Floor Plate Part Render
- Rear Frame Part Render
- Port Rear Frame Part Render
- Light Sensor Plate Part Render
- Sky Job Kinds
- Sky Spike Job Kinds
- Captive Portal Sign-in Screenshot
- Port End Frame Part Render
- Portal Host Test Runner
- Settings Host Test Runner
- Guide Shot Group Merge
- Projector IR Package

## God Nodes (most connected - your core abstractions)
1. `Building the cage (ASSEMBLY.md build guide)` - 97 edges
2. `SkyClient` - 74 edges
3. `SkyClient` - 58 edges
4. `Enclosure README (index of the printed open cage)` - 38 edges
5. `KomorebiEngine` - 37 edges
6. `EditScreen` - 37 edges
7. `ReplayScreen` - 33 edges
8. `Komorebi box cage: working notes (CAGE.md)` - 33 edges
9. `Sequence` - 32 edges
10. `tests README: DVI and WiFi setup notes` - 32 edges

## Surprising Connections (you probably didn't know these)
- `portal_core.* (hotspot rules without hardware, host-tested)` --references--> ``  [EXTRACTED]
  README.md → main/portal_core.h
- `Changes to main/ (protocol-generic sending and the markers)` --references--> `send()`  [INFERRED]
  projector_ir/SPEC.md → main/projector.cpp
- `The firmware checks everything again (400 with the wrong field's name)` --references--> `checkSave()`  [INFERRED]
  settings_page.md → main/portal_core.cpp
- `NTP at every switch-on and every start of Running` --references--> `clockAfterBoot()`  [EXTRACTED]
  evening_schedule.md → main/schedule.cpp
- `Schedule window (start time 16:00, off time 21:00, may run past midnight)` --references--> `insideWindow()`  [EXTRACTED]
  evening_schedule.md → main/schedule.cpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Assembly picture pipeline: build scenes, take raw pictures in Fusion, draw the marks** — enclosure_cad_build_guide_shots, enclosure_cad_fusion_guide_shots, enclosure_cad_annotate_assembly, enclosure_cad_readme_komorebi_assembly_guide [EXTRACTED 1.00]
- **Boot-time precomputation** — assets_frame_pipeline_entropy_seed, assets_frame_pipeline_palette_sprite, assets_frame_pipeline_vignette_tables, assets_frame_pipeline_dapples [EXTRACTED 1.00]
- **Per-frame render flow** — assets_frame_pipeline_wind, assets_frame_pipeline_per_dapple_math, assets_frame_pipeline_additive_blit, assets_frame_pipeline_vignette_pass, assets_frame_pipeline_swap_vsync_flip [EXTRACTED 1.00]
- **Surprise-me press to fresh constellation pipeline** — assets_mood_button_surprise_me, assets_mood_button_debounce, assets_mood_button_new_deal, assets_mood_button_fresh_constellation [EXTRACTED 1.00]
- **Hardware assembly: Pico 2 W with encoder, button and DVI Sock** — assets_wiring_bb_pico_2_w, assets_wiring_bb_rotary_encoder_module, assets_wiring_bb_push_button, assets_wiring_bb_dvi_sock [EXTRACTED 1.00]
- **Wiring image pipeline: Fritzing sketch to breadboard export to HTML card to wiring.png** — assets_wiring_card_wiring_tidy_fzz, assets_wiring_card_wiring_tidy_bb_png, assets_wiring_card, assets_wiring_card_shot, assets_wiring_card_wiring_png [EXTRACTED 1.00]
- **Power chain: DC jack to buck converter to diode to Pico VSYS, fan on the buck output** — assets_wiring_card_dc_jack, assets_wiring_card_buck_converter, assets_wiring_card_diode, assets_wiring_card_vsys, assets_wiring_card_fan, assets_wiring_card_pico_2_w [EXTRACTED 1.00]
- **Power distribution chain** — assets_wiring_dc_jack, assets_wiring_buck_converter, assets_wiring_diode, assets_wiring_pico_2_w, assets_wiring_fan [EXTRACTED 1.00]
- **Projector signal and control path** — assets_wiring_dvi_sock, assets_wiring_j5_5v_wire, assets_wiring_ir_led, assets_wiring_projector [EXTRACTED 1.00]
- **Power Distribution: Jack to Buck to Fan, Pico VSYS and DVI Sock** — assets_wiring_tidy_bb_dc_jack, assets_wiring_tidy_bb_buck_converter, assets_wiring_tidy_bb_series_diode, assets_wiring_tidy_bb_fan, assets_wiring_tidy_bb_pico_2_w, assets_wiring_tidy_bb_dvi_sock [EXTRACTED 1.00]
- **Cage enclosure assembly with grill, speaker and top plate** — enclosure_assets_cage_11_front_grill_slots_cage_frame, enclosure_assets_cage_11_front_grill_slots_slotted_front_grill, enclosure_assets_cage_11_front_grill_slots_front_speaker, enclosure_assets_cage_11_front_grill_slots_screwed_top_plate [EXTRACTED 1.00]
- **Components packed into the cage around the blower** — enclosure_assets_cage_09_blower_blower, enclosure_assets_cage_09_blower_hdmi_adapter, enclosure_assets_cage_09_blower_dc_plug, enclosure_assets_cage_09_blower_dc_jack, enclosure_assets_cage_09_blower_buck_converter, enclosure_assets_cage_09_blower_lever_connector, enclosure_assets_cage_09_blower_cage [EXTRACTED 1.00]
- **Two plates and three upright frames make the box, with a grill on the front** — enclosure_cage_floor_plate, enclosure_cage_floor_plate_port, enclosure_cage_top_plate, enclosure_cage_top_plate_port, enclosure_cage_end_frame, enclosure_cage_end_frame_port, enclosure_cage_rear_frame, enclosure_cage_rear_frame_port, enclosure_cage_front_grill [EXTRACTED 1.00]
- **Cage parts sliced with supports on (sideways screw bosses)** — enclosure_3d_printing_05_cage_end_frame_print_sheet, enclosure_3d_printing_06_cage_end_frame_port_print_sheet, enclosure_3d_printing_07_cage_rear_frame_print_sheet, enclosure_3d_printing_08_cage_rear_frame_port_print_sheet, enclosure_3d_printing_11_cage_front_grill_slots_print_sheet [EXTRACTED 1.00]
- **Parts sliced with supports on** — enclosure_3d_printing_16_blower_holder_bracket_print_sheet, enclosure_3d_printing_18_wago_holder_bracket_print_sheet, enclosure_3d_printing_21_ir_holder_outer_cap_print_sheet [EXTRACTED 1.00]
- **Nine-step build of the cage, from the bench to the modules** — enclosure_assembly_inserts_first, enclosure_assembly_step_1_on_the_bench, enclosure_assembly_step_2_floor, enclosure_assembly_step_3_frames_onto_the_floor, enclosure_assembly_step_4_projector, enclosure_assembly_step_5_port_end_frame, enclosure_assembly_step_6_port_bay, enclosure_assembly_step_7_top, enclosure_assembly_step_8_front_grill, enclosure_assembly_step_9_modules [EXTRACTED 1.00]
- **Fastening frames to base plate with M3x8 screws** — enclosure_assets_assembly_s3_frames_exploded_rear_frames, enclosure_assets_assembly_s3_frames_exploded_end_frame, enclosure_assets_assembly_s3_frames_exploded_base_plates, enclosure_assets_assembly_s3_frames_exploded_m3x8_screws [EXTRACTED 1.00]
- **Projector installation step** — enclosure_assets_assembly_s4_projector_exploded_projector, enclosure_assets_assembly_s4_projector_exploded_hdmi_plug, enclosure_assets_assembly_s4_projector_exploded_dc_plug, enclosure_assets_assembly_s4_projector_exploded_camera_screw [EXTRACTED 1.00]
- **Terminal block clamping: block, clamp bar, M3x8 screw, hex key** — enclosure_assets_assembly_s6_terminal_exploded_terminal_block, enclosure_assets_assembly_s6_terminal_exploded_terminal_clamp_bar, enclosure_assets_assembly_s6_terminal_exploded_m3x8_screw, enclosure_assets_assembly_s6_terminal_exploded_hex_key [EXTRACTED 1.00]
- **Device adapters: one printed holder per bought device** — enclosure_assembly_pico_holder, enclosure_assembly_buck_tray, enclosure_assembly_sensor_module_plate, enclosure_assembly_terminal_block_clamp_bar, enclosure_assembly_blower_bracket, enclosure_assembly_wago_bracket, enclosure_assembly_ir_inner_block, enclosure_assembly_ir_outer_cap [EXTRACTED 1.00]
- **Nine principles taken from Jay Doscher's builds** — enclosure_design_language_small_flat_parts_joined, enclosure_design_language_repeated_panels_and_corners, enclosure_design_language_one_adapter_per_device, enclosure_design_language_print_flat_no_supports, enclosure_design_language_screws_and_threads, enclosure_design_language_wires_get_a_place, enclosure_design_language_air_gaps, enclosure_design_language_build_it_up_in_steps, enclosure_design_language_the_look [EXTRACTED 1.00]
- **Parts of the enclosure rear assembly** — enclosure_assets_assembly_i_rear_port_rear_frame, enclosure_assets_assembly_i_rear_ir_block, enclosure_assets_assembly_i_rear_pico_holder, enclosure_assets_assembly_i_rear_rear_frame [EXTRACTED 1.00]
- **Evening schedule two-state machine: Running and Resting, changed only by restart, state kept in scratch registers** — evening_schedule_running_state, evening_schedule_resting_state, evening_schedule_state_change_is_a_restart, evening_schedule_powman_scratch_registers, evening_schedule_schedule_window, evening_schedule_switch_on, evening_schedule_off_time_sequence, evening_schedule_running_mark [EXTRACTED 1.00]
- **One-time boot setup steps** — assets_frame_pipeline_entropy_seed, assets_frame_pipeline_palette_sprite, assets_frame_pipeline_vignette_tables, assets_frame_pipeline_dapples [EXTRACTED 1.00]
- **Per-frame render pipeline** — assets_frame_pipeline_wind, assets_frame_pipeline_per_dapple_math, assets_frame_pipeline_additive_blit, assets_frame_pipeline_vignette_pass, assets_frame_pipeline_swap_vsync_flip [EXTRACTED 1.00]
- **Exploded Enclosure Assembly Stack** — assets_3d_enclosure_exploded_top_lid, assets_3d_enclosure_exploded_middle_shell, assets_3d_enclosure_exploded_bottom_plate, assets_3d_enclosure_exploded_pico_board [EXTRACTED 1.00]
- **Timed Power-On IR Sequence** — projector_ir_assets_edit_power_key, projector_ir_assets_edit_input_keys, projector_ir_assets_edit_wait_timing [EXTRACTED 1.00]
- **Profile build pipeline: profile, config copy, compile, uf2** — projector_ir_assets_build_done_profile_yg300_kleinanzeigen, projector_ir_assets_build_done_copy_of_main_build, projector_ir_assets_build_done_arduino_cli_compile, projector_ir_assets_build_done_built_uf2 [EXTRACTED 1.00]
- **Arduino toolchain prerequisites checked by projector_ir** — projector_ir_assets_checks_arduino_cli, projector_ir_assets_checks_rp2040_board_support, projector_ir_assets_checks_picodvi_library, projector_ir_assets_checks_irremote_library [EXTRACTED 1.00]
- **projector_ir guided flow: Checks, Profiles, Record, Edit, Replay, Save, Build and flash** — projector_ir_readme_checks_screen, projector_ir_readme_profiles_screen, projector_ir_readme_record_screen, projector_ir_readme_edit_screen, projector_ir_readme_replay_screen, projector_ir_readme_save_screen, projector_ir_readme_build_and_flash_screen [EXTRACTED 1.00]
- **Profile build and flash flow** — projector_ir_assets_build_working_yg300_kleinanzeigen, projector_ir_assets_build_working_profile_copy_of_main, projector_ir_assets_build_working_arduino_cli_compile, projector_ir_assets_build_working_build_and_flash [EXTRACTED 1.00]
- **S1 blower installed in truss frame** — enclosure_assets_assembly_s1_blower_after_blower_fan, enclosure_assets_assembly_s1_blower_after_fan_mount, enclosure_assets_assembly_s1_blower_after_truss_frame [EXTRACTED 1.00]
- **Blower mounting sequence: bracket, screws, blower, clamp bar, clamp screw** — enclosure_assets_assembly_s1_blower_exploded_blower_bracket, enclosure_assets_assembly_s1_blower_exploded_bracket_screws, enclosure_assets_assembly_s1_blower_exploded_blower, enclosure_assets_assembly_s1_blower_exploded_clamp_bar, enclosure_assets_assembly_s1_blower_exploded_clamp_screw [EXTRACTED 1.00]
- **S1 controls panel assembly** — enclosure_assets_assembly_s1_controls_exploded_panel, enclosure_assets_assembly_s1_controls_exploded_encoder, enclosure_assets_assembly_s1_controls_exploded_button, enclosure_assets_assembly_s1_controls_exploded_dc_socket, enclosure_assets_assembly_s1_controls_exploded_ir_block, enclosure_assets_assembly_s1_controls_exploded_ir_cap, enclosure_assets_assembly_s1_controls_exploded_m3x12_screws [EXTRACTED 1.00]
- **Pico mounting stack: board, holder, rear frame and fasteners** — enclosure_assets_assembly_s1_pico_exploded_pico, enclosure_assets_assembly_s1_pico_exploded_pico_holder, enclosure_assets_assembly_s1_pico_exploded_rear_frame, enclosure_assets_assembly_s1_pico_exploded_m2_5x5_screws, enclosure_assets_assembly_s1_pico_exploded_m3x8_screws [EXTRACTED 1.00]
- **Floor plate assembly: seam strap then buck tray** — enclosure_assets_assembly_s2_floor_exploded_floor_plate, enclosure_assets_assembly_s2_floor_exploded_seam_strap, enclosure_assets_assembly_s2_floor_exploded_m3x8_screws, enclosure_assets_assembly_s2_floor_exploded_buck_tray, enclosure_assets_assembly_s2_floor_exploded_m3x6_screws [EXTRACTED 1.00]
- **Electronics fitted to the enclosure walls before the projector** — enclosure_assets_assembly_s4_projector_before_carrier_board, enclosure_assets_assembly_s4_projector_before_connector_board, enclosure_assets_assembly_s4_projector_before_black_module, enclosure_assets_assembly_s4_projector_before_panel_jack, enclosure_assets_assembly_s4_projector_before_panel_button [EXTRACTED 1.00]
- **Wago connector mounting assembly** — enclosure_assets_assembly_s6_wago_exploded_wago_bracket, enclosure_assets_assembly_s6_wago_exploded_bracket_screws, enclosure_assets_assembly_s6_wago_exploded_wago_connectors, enclosure_assets_assembly_s6_wago_exploded_wago_clamp_bar, enclosure_assets_assembly_s6_wago_exploded_clamp_screw [EXTRACTED 1.00]
- **Step 7 top closure: plates, strap and M3x8 screws** — enclosure_assets_assembly_s7_top_exploded_top_plates, enclosure_assets_assembly_s7_top_exploded_m3x8_top_screws, enclosure_assets_assembly_s7_top_exploded_seam_strap, enclosure_assets_assembly_s7_top_exploded_m3x8_strap_screws [EXTRACTED 1.00]
- **Front grill fastening to frame** — enclosure_assets_assembly_s8_grill_exploded_front_grill, enclosure_assets_assembly_s8_grill_exploded_m3x8_screws, enclosure_assets_assembly_s8_grill_exploded_truss_frame, enclosure_assets_assembly_s8_grill_exploded_hex_key [EXTRACTED 1.00]
- **Underside Module Mounting Step** — enclosure_assets_assembly_s9_modules_exploded_light_sensor, enclosure_assets_assembly_s9_modules_exploded_sensor_plate, enclosure_assets_assembly_s9_modules_exploded_tripod_adapter [EXTRACTED 1.00]
- **Place resolution: stored on the unit, fixed in config.h, then the network** — sky_place_eeprom_place_record, sky_place_sky_place_fixed, sky_place_ip_api, sky_place_setplace [EXTRACTED 1.00]
- **Surprise Me button flow** — assets_mood_button_surprise_me, assets_mood_button_debounce, assets_mood_button_new_deal, assets_mood_button_fresh_constellation [EXTRACTED 1.00]
- **Power distribution and wiring in enclosure corner** — enclosure_assets_assembly_s6_wago_after_wago_splitter, enclosure_assets_assembly_s6_wago_after_lever_connectors, enclosure_assets_assembly_s6_wago_after_cooling_fan, enclosure_assets_assembly_s6_wago_after_rear_panel_connectors [INFERRED 0.65]
- **Cage parts printed as a main piece plus a 'port' piece** — enclosure_3d_printing_01_cage_floor_plate_print_sheet, enclosure_3d_printing_02_cage_floor_plate_port_print_sheet, enclosure_3d_printing_03_cage_top_plate_print_sheet, enclosure_3d_printing_04_cage_top_plate_port_print_sheet, enclosure_3d_printing_05_cage_end_frame_print_sheet, enclosure_3d_printing_06_cage_end_frame_port_print_sheet, enclosure_3d_printing_07_cage_rear_frame_print_sheet, enclosure_3d_printing_08_cage_rear_frame_port_print_sheet, enclosure_3d_printing_09_cage_seam_strap_x2_print_sheet [INFERRED 0.75]
- **Internal component holders, parts 13 to 22, sliced in one batch** — enclosure_3d_printing_13_buck_converter_holder_tray_print_sheet, enclosure_3d_printing_14_buck_converter_holder_clamp_bar_print_sheet, enclosure_3d_printing_15_terminal_block_holder_clamp_bar_print_sheet, enclosure_3d_printing_16_blower_holder_bracket_print_sheet, enclosure_3d_printing_17_blower_holder_clamp_bar_print_sheet, enclosure_3d_printing_18_wago_holder_bracket_print_sheet, enclosure_3d_printing_19_wago_holder_clamp_bar_print_sheet, enclosure_3d_printing_20_ir_holder_inner_block_print_sheet, enclosure_3d_printing_21_ir_holder_outer_cap_print_sheet, enclosure_3d_printing_22_light_sensor_module_plate_print_sheet [INFERRED 0.75]
- **Power section of the enclosure** — enclosure_assets_assembly_s6_buck_after_buck_converter, enclosure_assets_assembly_s6_buck_after_panel_round_jack, enclosure_assets_assembly_s6_buck_after_distribution_block, enclosure_assets_assembly_s6_buck_after_lever_connectors [INFERRED 0.75]
- **Pico mounted to slotted plate with fasteners** — enclosure_assets_assembly_s1_pico_after_pico_board, enclosure_assets_assembly_s1_pico_after_slotted_plate, enclosure_assets_assembly_s1_pico_after_screws [INFERRED 0.75]
- **Power path at the projector's rear** — enclosure_assets_assembly_s4_projector_after_dc_barrel_socket, enclosure_assets_assembly_s4_projector_after_dc_plug_adapter, enclosure_assets_assembly_s4_projector_after_mini_projector [INFERRED 0.75]
- **What reaches the projector: DVI Sock video, J5 5 V on HDMI pin 18, IR LED wake and input switch** — assets_wiring_card_pico_dvi_sock, assets_wiring_card_j5_5v_wire, assets_wiring_card_ir_led, assets_wiring_card_projector, assets_wiring_card_pico_2_w [INFERRED 0.85]
- **Inputs read by the Pico** — assets_wiring_ky040_encoder, assets_wiring_surprise_button, assets_wiring_bh1750 [INFERRED 0.85]
- **Top frame assembly: split plates, bridge tab and screws** — enclosure_assets_cage_04_top_top_frame, enclosure_assets_cage_04_top_split_plate_joint, enclosure_assets_cage_04_top_socket_head_screws [INFERRED 0.85]
- **Buck converter mounting assembly** — enclosure_assets_cage_07_buck_tray_buck_converter_module, enclosure_assets_cage_07_buck_tray_board_tray, enclosure_assets_cage_07_buck_tray_socket_head_screws [INFERRED 0.85]
- **Panel-mounted controls and socket on cage wall** — enclosure_assets_cage_02_rear_left_knurled_knob, enclosure_assets_cage_02_rear_left_red_push_button, enclosure_assets_cage_02_rear_left_round_socket [INFERRED 0.85]
- **Screw-assembled cage underside** — enclosure_assets_cage_03_underside_bottom_plate, enclosure_assets_cage_03_underside_threaded_mount, enclosure_assets_cage_03_underside_dome, enclosure_assets_cage_03_underside_truss_side_walls [INFERRED 0.85]
- **What breaks with DVI live, and the sigh that sidesteps it** — tests_readme_eeprom_dvi_spike, tests_readme_core1reset_flash_spike, tests_readme_sky_spike, tests_readme_flash_writes_before_display_begin, tests_readme_dvi_live_constraints, tests_readme_watchdog_scratch_registers, tests_readme_the_sigh [INFERRED 0.85]
- **Clamp bars that close a component holder** — enclosure_3d_printing_14_buck_converter_holder_clamp_bar_print_sheet, enclosure_3d_printing_15_terminal_block_holder_clamp_bar_print_sheet, enclosure_3d_printing_17_blower_holder_clamp_bar_print_sheet, enclosure_3d_printing_19_wago_holder_clamp_bar_print_sheet [INFERRED 0.85]
- **Screwed open-frame enclosure structure** — enclosure_assets_assembly_hero_top_plate, enclosure_assets_assembly_hero_truss_side_panel, enclosure_assets_assembly_hero_vented_side_panel, enclosure_assets_assembly_hero_socket_head_screws [INFERRED 0.85]
- **Printed internal holders of the enclosure** — enclosure_assets_assembly_i_holders_blower_bracket, enclosure_assets_assembly_i_holders_wago_bracket, enclosure_assets_assembly_i_holders_buck_tray [INFERRED 0.85]
- **Components housed in the enclosure cage** — enclosure_assets_cage_08_front_grill_truss_cage_frame, enclosure_assets_cage_08_front_grill_speaker, enclosure_assets_cage_08_front_grill_lever_connectors, enclosure_assets_cage_08_front_grill_pin_header [INFERRED 0.85]
- **12 V power chain in the port bay: socket, terminal block, projector, buck converter, Wagos, blower** — enclosure_cage_dc_socket, enclosure_cage_terminal_block, enclosure_cage_dc_plug_adapter, enclosure_cage_yg300_projector, enclosure_cage_buck_converter, enclosure_cage_wago_221, enclosure_cage_blower [INFERRED 0.85]
- **From profile JSON to the config.h block to what main/ sends** — projector_ir_spec_profile_data_shape, projector_ir_spec_config_h_block, projector_ir_spec_projectorkey, projector_ir_spec_projectorstep, projector_ir_spec_projector_select_input, projector_ir_spec_projector_off_presses, projector_ir_spec_changes_to_main [INFERRED 0.85]
- **Record, replay, build and flash profile workflow** — projector_ir_assets_profiles_learning_program, projector_ir_assets_profiles_record_remote, projector_ir_assets_profiles_replay, projector_ir_assets_profiles_build_flash [INFERRED 0.85]
- **Replay verification flow before saving** — projector_ir_assets_replay_ready_power_on_sync, projector_ir_assets_replay_ready_timed_key_sequence, projector_ir_assets_replay_ready_hdmi_ok_check, projector_ir_assets_replay_ready_save_step [INFERRED 0.85]
- **S1 panel-mounted controls** — enclosure_assets_assembly_s1_controls_after_knurled_knob, enclosure_assets_assembly_s1_controls_after_red_push_button, enclosure_assets_assembly_s1_controls_after_round_jack, enclosure_assets_assembly_s1_controls_after_control_panel_plate [INFERRED 0.85]
- **Front panel controls and connectors** — enclosure_assets_assembly_s3_frames_after_rotary_knob, enclosure_assets_assembly_s3_frames_after_red_push_button, enclosure_assets_assembly_s3_frames_after_round_socket, enclosure_assets_assembly_s3_frames_after_top_bracket [INFERRED 0.85]
- **Fastening the port end frame to the base from below** — enclosure_assets_assembly_s5_port_end_exploded_port_end_frame, enclosure_assets_assembly_s5_port_end_exploded_m3x8_screws, enclosure_assets_assembly_s5_port_end_exploded_base_plate, enclosure_assets_assembly_s5_port_end_exploded_hex_key [INFERRED 0.85]
- **Buck converter clamped into cradle** — enclosure_assets_assembly_s6_buck_exploded_buck_converter, enclosure_assets_assembly_s6_buck_exploded_buck_cradle, enclosure_assets_assembly_s6_buck_exploded_clamp_bar, enclosure_assets_assembly_s6_buck_exploded_clamp_screw, enclosure_assets_assembly_s6_buck_exploded_heat_set_insert [INFERRED 0.85]
- **Components enclosed beneath the top frame** — enclosure_assets_assembly_s7_top_after_top_frame, enclosure_assets_assembly_s7_top_after_projector, enclosure_assets_assembly_s7_top_after_speaker, enclosure_assets_assembly_s7_top_after_pico_board [INFERRED 0.85]
- **Screwed-together open enclosure assembly** — enclosure_assets_assembly_s8_grill_after_slotted_grill_panel, enclosure_assets_assembly_s8_grill_after_truss_frame, enclosure_assets_assembly_s8_grill_after_socket_head_screws, enclosure_assets_assembly_s8_grill_after_top_plate_inserts [INFERRED 0.85]
- **Printed parts that make up the Cage** — enclosure_3d_printing_01_cage_floor_plate_cage, enclosure_3d_printing_01_cage_floor_plate_print_sheet, enclosure_3d_printing_02_cage_floor_plate_port_print_sheet, enclosure_3d_printing_03_cage_top_plate_print_sheet, enclosure_3d_printing_04_cage_top_plate_port_print_sheet, enclosure_3d_printing_05_cage_end_frame_print_sheet, enclosure_3d_printing_06_cage_end_frame_port_print_sheet, enclosure_3d_printing_07_cage_rear_frame_print_sheet, enclosure_3d_printing_08_cage_rear_frame_port_print_sheet, enclosure_3d_printing_09_cage_seam_strap_x2_print_sheet, enclosure_3d_printing_11_cage_front_grill_slots_print_sheet [INFERRED 0.95]
- **Settings page HTTP protocol between phone and lamp** — settings_page_captive_portal, settings_page_get_root, settings_page_get_state, settings_page_post_alive, settings_page_post_scan, settings_page_post_save, settings_page_post_close [EXTRACTED 1.00]
- **Records sharing the last flash sector (one EEPROM size of 512)** — settings_page_record_kom1, settings_page_record_plc1, settings_page_record_set1, settings_page_record_try1, settings_page_eeprom_size_512, settings_page_record_magic_and_checksum [EXTRACTED 1.00]
- **Two hard-won facts: WiFi, flash and video on one Pico** — readme_flash_rule, readme_wifi_traffic_rule, readme_sigh, readme_watchdog_scratch_registers, readme_flash_dvi_spikes, readme_sky_spike [EXTRACTED 1.00]
- **Lamp tab sections: hours, weekends, time zone, sky, save** — assets_settings_page_phone_lamp_1_wifi_lamp_tabs, assets_settings_page_phone_lamp_1_hours_window, assets_settings_page_phone_lamp_1_weekends_window, assets_settings_page_phone_lamp_1_time_zone_window, assets_settings_page_phone_lamp_1_sky_window, assets_settings_page_phone_lamp_1_save_settings_window [EXTRACTED 1.00]
- **Settings that decide when the lamp is on and which sky it follows** — assets_settings_page_phone_lamp_2_on_off_time_window, assets_settings_page_phone_lamp_1_weekends_window, assets_settings_page_phone_lamp_2_time_zone_window, assets_settings_page_phone_lamp_2_sky_window, assets_settings_page_phone_lamp_2_save_settings_window [INFERRED 0.85]
- **Post-save confirmation state of the settings page** — assets_settings_page_phone_saved_status_dot_green, assets_settings_page_phone_saved_saved_window, assets_settings_page_phone_saved_restart_message [INFERRED 0.85]
- **WiFi credentials form: pick a scanned network, give or keep its password, save** — assets_settings_page_phone_wifi_network_dropdown, assets_settings_page_phone_wifi_password_field, assets_settings_page_phone_wifi_show_password_checkbox, assets_settings_page_phone_wifi_scan_again_button, assets_settings_page_phone_wifi_save_button [INFERRED 0.85]
- **Path-titled windows that make up the terminal look** — assets_settings_page_phone_wifi_page_header, assets_settings_page_phone_wifi_wifi_window, assets_settings_page_phone_wifi_save_settings_window, assets_settings_page_phone_wifi_terminal_look [INFERRED 0.85]

## Communities (205 total, 15 thin omitted)

### Community 0 - "Cage CAD Builder"
Cohesion: 0.08
Nodes (38): _appearance(), buck_tray(), chamfer_edge(), cut(), cut_ports(), cyl(), derived(), end_frame() (+30 more)

### Community 1 - "Settings Page Script"
Cohesion: 0.11
Nodes (51): alive(), ask(), askState(), choose(), chosen(), clearErrors(), clockIn(), closePage() (+43 more)

### Community 2 - "Cage Assembly Steps and Parts"
Cohesion: 0.04
Nodes (47): Building the cage (ASSEMBLY.md build guide), Step pictures: before, exploded, after, with solid and dashed rings, F1 M3x8 screw (part render: black cylinder-head screw, threaded shank), f2-m3x12 part render: black M3x12 cylindrical-head screw, M3x6 cylindrical-head screw (part render, f3), F4 M2.5x5 Socket Head Screw (part render), M3 brass threaded insert (knurled, heat-set style), F5 M3 threaded insert part render (CAD view) (+39 more)

### Community 3 - "Guide Shot Builder"
Cohesion: 0.09
Nodes (30): add(), arrows(), base(), box(), camera(), comes(), corners(), face_point() (+22 more)

### Community 4 - "Sky Vector Computation"
Cohesion: 0.10
Nodes (36): clamp01(), computeVector(), decay(), deg(), findKey(), jsonNumber(), jsonObject(), jsonString() (+28 more)

### Community 5 - "WiFi Portal Firmware"
Cohesion: 0.08
Nodes (25): clearTry(), drop(), End, Closed, Open, Saved, feed(), handleAlive() (+17 more)

### Community 6 - "Evening Schedule Spec"
Cohesion: 0.10
Nodes (40): Evening schedule: spec, Switch the projector's 12 V with a logic-level MOSFET on GP20, Always-on timer keeps the time across restarts (aon_timer_set_time), Bench tests (Kleinanzeigen YG300 on the wall, 2026-11-29), BH1750 light sensor (not used, stays wired), WiFi join failure (status 4) caused by an extra 4 s wait at boot, Build steps (spec, clock, resting, off time, switch-on, bench tests, docs, run now by hand), Schedule block in config.h (SCHEDULE_ENABLED, SCHEDULE_START, SCHEDULE_OFF, SCHEDULE_SKIP_WEEKENDS, SCHEDULE_TIMEZONE) (+32 more)

### Community 7 - "Settings Page Phone Screenshots"
Cohesion: 0.07
Nodes (37): Phone screenshot: komorebi settings page, lamp tab, Captive portal sign-in view ("Sign in to komorebi", 192.168.4.1), ~/hours/ window: on from 04:00 PM, off at 09:00 PM, "On for 5 hours.", "~ $ save-settings" window (top edge visible at the bottom of the screen), ~/sky/ window: "The light answers the real sky of this place." automatic (where the lamp is) or a city, Status dot (green) in the page header, ~/time-zone/ window: Europe/Berlin, local time readout, "change time zone" button, ~/weekends/ window: "on, like every day" or "off on saturday and sunday" (+29 more)

### Community 8 - "Settings Record Core"
Cohesion: 0.10
Nodes (37): begin(), changeDay(), checksum(), clockTime(), digit(), ends(), firstWrong(), formatTime() (+29 more)

### Community 9 - "Wiring Card and Breadboard"
Cohesion: 0.08
Nodes (37): Wiring Card (wiring_card.html), 3V3 OUT (pin 36), not the 3V3_EN pad (pin 37), BH1750 light sensor (SDA GP2, SCL GP3), Buck converter, CommitMono font, 400 and 700 (embedded woff2), Connections tables (part / pin, Pico 2 W, physical pin), DC jack, Diode between buck +VOUT and Pico VSYS (+29 more)

### Community 10 - "Sky Spike Client"
Cohesion: 0.05
Nodes (24): SkyClient, BUF, client_, consecFail_, downSinceMs_, due_, ipHost_, ipPath_ (+16 more)

### Community 11 - "Print Profiles and Plates"
Cohesion: 0.16
Nodes (38): Cage (3D-printed enclosure cage), Original Prusa MINI & MINI+ (180 x 180 x 180 mm), Shared print profile (0.15 mm layers, 25 % gyroid, PLA), 01 Cage floor plate (print sheet), Prusament PLA filament, PrusaSlicer 2.9.7, 02 Cage floor plate port (print sheet), 03 Cage top plate (print sheet) (+30 more)

### Community 12 - "IR Edit Screen"
Cohesion: 0.10
Nodes (4): EditScreen, done(), done(), seconds()

### Community 13 - "Sky Client Interface"
Cohesion: 0.06
Nodes (26): SkyClient::localNow(), SkyClient::localNow(), SkyClient, BUF, client_, consecFail_, downSinceMs_, due_ (+18 more)

### Community 14 - "Settings Page Guide"
Cohesion: 0.09
Nodes (30): Settings page, Between page and firmware (HTTP protocol), Buttons ('surprise me' and encoder actions), Closing (3 minutes with nobody on it, 15 minutes at most with an open page), Fresh start (power-on or first start after a flash, scratch register empty), GET /state (what is saved and what was found, JSON), Hold 'surprise me' for 3 s opens the settings, Host tests (tests/settings_host, tests/portal_host, tests/schedule_host) (+22 more)

### Community 15 - "Projector IR Screens"
Cohesion: 0.14
Nodes (3): header(), footer_text(), Replay tally rules (restarts on a change that changes what gets sent)

### Community 16 - "Controls and Arduino Fakes"
Cohesion: 0.09
Nodes (24): ClickButton, Event, CLICK, HOLD, NONE, holdMs_, pin_, pressedAt_ (+16 more)

### Community 17 - "Schedule Host Tests"
Cohesion: 0.11
Nodes (22): decideStart(), startStep(), testStartPaths(), Unit, byHand, fresh, hotspot, keptClock (+14 more)

### Community 18 - "Host Test Suites"
Cohesion: 0.15
Nodes (17): daysFromCivil(), localIs(), main(), offsBetween(), plan(), show(), testClockChanges(), testLocalTime() (+9 more)

### Community 19 - "Time Zone Conversion"
Cohesion: 0.15
Nodes (31): changeDay(), changeUtc(), civilFromDays(), dayOf(), digit(), dstAt(), hasWindow(), inWindow() (+23 more)

### Community 20 - "IR Record Screen"
Cohesion: 0.10
Nodes (5): known_names(), Recording, Row, RecordScreen, seconds()

### Community 21 - "Project Readme Overview"
Cohesion: 0.10
Nodes (29): Clock from NTP kept in the RP2350 always-on timer, Build and flash, Raspberry Pi Pico/RP2040/RP2350 Arduino core (Earle Philhower), Enclosure (cage with the projector), Evening schedule (on at 16:00, off at 21:00), evening_schedule.md (schedule spec), flash.sh (compile and flash any sketch, macOS arduino-cli), IR LED on GP21 (+21 more)

### Community 22 - "Schedule Runtime"
Cohesion: 0.17
Nodes (25): What changes in main/, aonTime(), carryRunByHand(), clearFlag(), clockAfterBoot(), fmtLocal(), fmtWindow(), freshStart() (+17 more)

### Community 23 - "Place Storage"
Cohesion: 0.12
Nodes (26): boot(), checksum(), clearRequest(), forget(), getText(), httpGet(), load(), logPlace() (+18 more)

### Community 24 - "Schedule State Machine"
Cohesion: 0.08
Nodes (30): Clock, clock, enabled, inside, window, fresh(), has(), ours() (+22 more)

### Community 25 - "IR Replay Screen"
Cohesion: 0.12
Nodes (3): ReplayScreen, second(), seconds()

### Community 26 - "IR Profiles Model"
Cohesion: 0.13
Nodes (11): from_dict(), step(), _key_to_dict(), known_power_keys(), load_all(), name_problem(), Profile, save() (+3 more)

### Community 27 - "Time Zone Table Builder"
Cohesion: 0.13
Nodes (10): _change(), check(), Clock, _hours(), make_table(), offered_names(), parse_rule(), read_zone_files() (+2 more)

### Community 28 - "IR Checks Screen"
Cohesion: 0.12
Nodes (5): main(), on_mount(), --port command-line flag (serial port instead of USB ID lookup), ChecksScreen, answered()

### Community 29 - "Annotation Sheet Drawing"
Cohesion: 0.14
Nodes (3): cells(), scene(), Sheet

### Community 30 - "Komorebi Engine"
Cohesion: 0.09
Nodes (12): KomorebiEngine, announceParam_, announceT0_, d_, disp_, fade_, lastContrast_, lastGainQ_ (+4 more)

### Community 31 - "Sky Place Setting"
Cohesion: 0.13
Nodes (23): , K_AUTO, K_COORDS, K_NAME, place.* (which sky the unit shows, lookup, stored place), settings.* / settings_core.* (times, weekends, time zone saved on the unit), Sigh (3-hourly breathe-out, reboot, fetch, breathe-in), storage.h (record layout in the last flash sector) (+15 more)

### Community 32 - "Tests Readme and Flash Script"
Cohesion: 0.15
Nodes (21): tests README: DVI and WiFi setup notes, bh1750_spike: BH1750 light sensor alone on I2C1 (SDA GP2, SCL GP3), Complement and mirror modes (double-click flips the sky offsets), core1reset_flash_spike: EEPROM.commit() after stopping core1 freezes the whole board, density_spike: how many dapples before additive blowout (8 to 28), dvigfx8_test spike: paletted double-buffered canvas, chosen for the piece, eeprom_dvi_spike: EEPROM.commit() with DVI live on RP2040, video core dies, Failure signals (+13 more)

### Community 33 - "Projector Cage Design Review"
Cohesion: 0.14
Nodes (20): 30 mm radial blower for the projector's heat sink, Blower holder: bracket, Blower holder: clamp bar, Buck converter MP1584EN (no mounting holes), DC plug adapter (male DC to screw terminals, AP214), DC socket (Socket Panel), Cage: end frame, port (-X end), CY HDMI plugs and ribbon (HDMI-CY-17-UP, HDMI-CY-17-DN) (+12 more)

### Community 34 - "Assembly Picture Annotator"
Cohesion: 0.13
Nodes (9): Camera, crops(), dot(), font(), group_of(), main(), mark_points(), place_names() (+1 more)

### Community 35 - "Projector IR Checks"
Cohesion: 0.19
Nodes (16): blocking(), Check, check_cli(), check_core(), check_libs(), check_pico(), _cli_install_route(), new_checks() (+8 more)

### Community 36 - "Design Principles in Assembly"
Cohesion: 0.13
Nodes (19): Blower clamp bar (Blower holder: clamp bar), Buck clamp bar (Buck converter holder: clamp bar), Buck converter, Buck tray (Buck converter holder: tray), Step 6.1: Terminal block, Step 6.2: Wagos, Step 6.3: Buck converter, Step 6: Port bay (+11 more)

### Community 37 - "Pico Serial Link"
Cohesion: 0.13
Nodes (7): find_picos(), LearningLink, open_learning(), PicoPort, Probe, probe(), JSON line protocol at 115200 baud (hello, rx, sent, error, send, send_raw)

### Community 38 - "Firmware Build and Flash"
Cohesion: 0.17
Nodes (9): build_komorebi(), build_learning(), BuildError, _compile(), _drive_roots(), _env(), find_drive(), flash() (+1 more)

### Community 39 - "Sky Spike Data Types"
Cohesion: 0.09
Nodes (21): Location, city, lat, lon, utc_offset_s, valid, OffsetRanges, breeze (+13 more)

### Community 40 - "Projector IR Readme and Screenshots"
Cohesion: 0.12
Nodes (18): projector_ir Build and flash screen, build in progress (screenshot), arduino-cli compile for rp2040:rp2040:rpipico2w, Build and flash komorebi with a projector profile, projector_ir block in main/config.h, yg300-kleinanzeigen profile (YG300 mini projector), projector_ir Record screen, ready state (TUI screenshot), HDMI OK test picture, Receiver test readout before recording (NEC 0x00 0xA8) (+10 more)

### Community 41 - "Portal Host Tests"
Cohesion: 0.19
Nodes (15): Form, v, good(), hex(), main(), oldChecksum(), OldCreds, check (+7 more)

### Community 42 - "Render and Config Headers"
Cohesion: 0.14
Nodes (6): init(), smoothstep01(), SunPos, azimuth_deg, elevation_deg, GET / (the page, gzipped, from flash)

### Community 43 - "Projector IR Tool Spec"
Cohesion: 0.18
Nodes (17): Edit screen (timeline: Power and Input groups), Edit warnings (short wait, long wait, cannot be sent), Test picture "HDMI OK" (frame and four colour bars), Held keys (held about 0.3 s or longer), IR noise ignored (stray signals counted, not shown as keys), IR receiver on GP22 (VS1838B, VCC on 3V3 OUT), Learning program (ir_learning) on the Pico, Power only profile (projector finds HDMI by itself) (+9 more)

### Community 44 - "Settings Page Checks"
Cohesion: 0.14
Nodes (10): base36(), city_table(), valid_cc(), valid_coord(), valid_pass(), valid_place_name(), valid_rule(), valid_ssid() (+2 more)

### Community 45 - "IR Sequence Model"
Cohesion: 0.18
Nodes (3): picked(), Sequence, Step

### Community 46 - "Inserts and Print Files"
Cohesion: 0.12
Nodes (15): Floor plate (Cage: floor plate), Floor plate, port (Cage: floor plate, port), Heat-set insert M3, 4.0 hole (64), M3 x 6 cap head screw (6), Seam strap (Cage: seam strap, printed twice), Step 2: Floor, Step 7: Top, Top plate (Cage: top plate) (+7 more)

### Community 47 - "IR Holder Renders"
Cohesion: 0.11
Nodes (19): CAD render: IR holder seen from outside the cage, Cage side wall with slotted openings, IR holder (screw-on bracket with window), Knurled rotary knob with triangle pointer, Raspberry Pi Pico board (silkscreen pins visible), Red push button, CAD render: IR holder seen from inside the cage, Brass threaded inserts beside the IR holder (+11 more)

### Community 48 - "Projector IR Decisions Log"
Cohesion: 0.16
Nodes (13): flash.sh script, usage(), projector_ir spec (decisions and build log), 1200 baud touch reboots the Pico into BOOTSEL, Build order (nine steps, each built and tested before the next), Building and flashing (compile, 1200 baud, wait for the drive, copy), Changes to main/ (protocol-generic sending and the markers), Cold-boot rule: keys only after a real power-on, Power in setup() before WiFi (+5 more)

### Community 49 - "Dapple State"
Cohesion: 0.11
Nodes (19): Dapple, act, ax1, ax2, ay1, ay2, bf, bp (+11 more)

### Community 50 - "Portal Save Validation"
Cohesion: 0.21
Nodes (17): checkSave(), coordinate(), digit(), digits(), hasControl(), is(), judgeHead(), letter() (+9 more)

### Community 51 - "Portal Core Types"
Cohesion: 0.12
Nodes (18): Field, len, s, Head, Fine, NotAForm, TooLong, Join (+10 more)

### Community 53 - "Settings Page Look and Build Rules"
Cohesion: 0.18
Nodes (13): One accent, green; red for errors only, amber for what is not saved, CAN design language (windows titled like file paths, mono type, lowercase labels, one accent colour), The CAN look tested (36412 bytes gzipped, mock.py, Pixel over the real hotspot, fresh reviewer), Change the page (build, then flash), Page size limit: 60000 bytes gzipped, A new field needs four places, Header (komorebi, ~/settings, #dot status dot), Inline /*CSS*/ and /*JS*/ placeholders (+5 more)

### Community 54 - "Settings Page Mock Lamp"
Cohesion: 0.19
Nodes (9): handler(), do_GET(), do_POST(), gone(), json(), send(), Lamp, main() (+1 more)

### Community 55 - "Enclosure Design Language"
Cohesion: 0.21
Nodes (9): Blower bracket (Blower holder: bracket), Enclosure design language (DESIGN_LANGUAGE.md), assets/doscher: 32 private reference images, kept out of git, Jay Doscher (reference builder, doscher.com), Design language log (2026-11-23, 2026-11-25, 2026-11-29), Meshtastic enclosure (Doscher, 2024), Open questions of the design language, Raspberry Pi Recovery Kit, the first (Doscher, 2019) (+1 more)

### Community 56 - "Flash Storage and Save"
Cohesion: 0.18
Nodes (13): begin(), commit(), get(), put(), The firmware checks everything again (400 with the wrong field's name), #done screen (title, text, more), POST /save (everything on both pages, form encoded), WiFi record KOM1 (at 0, 108 bytes) (+5 more)

### Community 57 - "Sky Client Jobs"
Cohesion: 0.21
Nodes (7): SkyClient::haveTime(), SkyClient::prepareRadioForDvi(), SkyClient::serviceJob(), SkyClient::tick(), SkyClient::weatherAgeHours(), SkyClient::serviceJob(), SkyClient::tick()

### Community 58 - "Projector IR Control"
Cohesion: 0.18
Nodes (8): boot(), irBegin(), protocolByName(), send(), switchOff(), tick(), projector::switchOff() (Power presses from loop() without blocking), ir_dvi_spike: sends IR while the DVI video runs (PASS)

### Community 59 - "Cage Seams and Print Constraints"
Cohesion: 0.16
Nodes (13): Buck converter holder: clamp bar, Buck converter holder: tray, Button (Switch Assembly), Cage: floor plate, port (-X part), G-code print files and plate sheets (3d-printing, PrusaSlicer 2.9.7), Projector model 126 x 80 x 47 against the real YG300 depth, Cage: rear frame, port (-X part, controls), Review, first round (2026-11-23, rough cage) (+5 more)

### Community 60 - "Portal Form Fields"
Cohesion: 0.12
Nodes (16): , F_CC, F_COUNT, F_KEEP_PASS, F_LAT, F_LON, F_NAME, F_OFF (+8 more)

### Community 61 - "Config Block Writer"
Cohesion: 0.18
Nodes (7): BlockError, find(), _hex(), _ident(), render(), write(), answered()

### Community 62 - "IR Profiles Screen"
Cohesion: 0.17
Nodes (3): close_all(), ProfilesScreen, seconds()

### Community 64 - "Wiring Diagram"
Cohesion: 0.30
Nodes (14): Wiring diagram and connection tables, BH1750 light sensor, Buck converter, DC jack, Series diode (buck +VOUT to VSYS), Pico DVI Sock (HDMI output), Cooling fan, IR LED 5 mm 940 nm (+6 more)

### Community 65 - "Fusion Script Routines"
Cohesion: 0.23
Nodes (14): main(), apply(), setv(), walk(), find(), gather(), paint(), say() (+6 more)

### Community 66 - "Sky-Answering Lamp Model"
Cohesion: 0.18
Nodes (15): Complement mode (default), Double press switches complement / mirror, ip-api.com (city-level location from the network), A lamp that answers the sky (sky model), Mirror mode, Neutral fallback when the sky is unknown, NTP (clock), Open-Meteo (weather, sunrise and sunset, time offset) (+7 more)

### Community 67 - "Renderer Architecture"
Cohesion: 0.17
Nodes (13): controls.* (RotaryEncoder ISR quadrature + ClickButton grammar), Dapple stamps (additive scaled radial sprite), Encoder parameters: warmth / breeze / density / contrast, engine.* (KomorebiEngine: dapples, palette, fades, announcements), Fresh constellation (ADC-seeded RNG re-deal), KY-040 rotary encoder, 8-bit paletted double-buffered framebuffer (DVIGFX8), Parameter announcement on the wall (+5 more)

### Community 68 - "Lamp and WiFi Page Panels"
Cohesion: 0.19
Nodes (14): GeoNames cities15000 (CC BY 4.0), Hours setting (on from, off at), The Lamp page, Hours section ~/hours/ (#start, #off time inputs), #page-lamp panel, #form settings form, Sky section ~/sky/ (radio group 'sky', #city-find search), Tab list (wifi, lamp) (+6 more)

### Community 69 - "Sky Client Status"
Cohesion: 0.29
Nodes (4): SkyClient::sun(), SkyClient::vector(), SkyClient::sun(), SkyClient::vector()

### Community 70 - "Front Grill and Air Gaps"
Cohesion: 0.22
Nodes (9): 1/4-20 x 10 camera screw (no model), Front grill, slots (Cage: front grill, slots), Front grill, truss bays (Cage: front grill), Open: the assembly order is not tried on the real parts, Projector (YG300), Step 4: Projector, Step 8: Front grill, Cluster Deck (Doscher, 2020) (+1 more)

### Community 71 - "Cage Front Grill Render"
Cohesion: 0.18
Nodes (14): Enclosure cage CAD render: front grill view, Lever-style wire connectors, Dual-row pin header on internal board, Screw-fastened flat panel assembly, Speaker driver in yellow housing, Top plate with circular openings and truss cutouts, Open truss-panel enclosure cage, Cage CAD render 11: front grill slots (+6 more)

### Community 72 - "Guide Shot Step Helpers"
Cohesion: 0.15
Nodes (9): bench_step(), cage_step(), inserts_in(), inside(), items(), occ_of(), rows_of(), screw_rows() (+1 more)

### Community 73 - "Fusion Picture Workflow"
Cohesion: 0.22
Nodes (11): CAD data and picture scripts (cad/README.md), Alan Wrench (hex key model, parked and switched off), guide-venv (Pillow and numpy through uv, not the system Python), komorebi-assembly-guide (Fusion file for the assembly pictures), Label text: CommitMono font, white tablets (TABLET, TABLET_ROUND), Mouse veil (Fusion highlight landing in a picture), Redo the pictures (seven-step workflow), Traps (picture scripts in Fusion) (+3 more)

### Community 74 - "Settings Page Build Script"
Cohesion: 0.24
Nodes (8): header(), js_text(), main(), packed(), page(), read(), zone_table(), table_text()

### Community 75 - "Portal Closer Timer"
Cohesion: 0.16
Nodes (10): Closer, forgottenMs_, lastSign_, lastTouch_, nobodyMs_, seen_, Why, Forgotten (+2 more)

### Community 76 - "Portal Save Outcomes"
Cohesion: 0.14
Nodes (14): PlaceDo, Auto, Keep, Set, SaveOut, cc, lat, lon (+6 more)

### Community 77 - "IR Profile Data and Codes"
Cohesion: 0.22
Nodes (12): Power and input profile (Power, then the keys that pick HDMI), power_off: Power once, or twice when the projector asks to confirm, Profile JSON files (profiles/, one per projector), Unknown remotes kept as raw timings (protocol RAW), yg300-aliexpress profile (YG300 mini projector, AliExpress), yg300-kleinanzeigen profile (YG300 mini projector, Kleinanzeigen), Open points, Profile data shape (keys, power, input, power_off, replay, notes) (+4 more)

### Community 79 - "Cage Working Notes"
Cohesion: 0.26
Nodes (13): Komorebi box cage: working notes (CAGE.md), 1/4-20 x 10 camera screw into the projector's tripod thread, Checks (interference, fastener copies, bed size, clearances), Fastener models (component Fasteners in komorebi-box, 130 copies), Fasteners (131 in all), Fusion traps (scripting pitfalls for the cage files), komorebi-box (Fusion assembly file, links bought parts and the cage), komorebi-cage (Fusion file, printed parts only) (+5 more)

### Community 80 - "Sky Spike Jobs"
Cohesion: 0.22
Nodes (3): SkyClient::haveTime(), SkyClient::prepareRadioForDvi(), SkyClient::weatherAgeHours()

### Community 81 - "Portal State"
Cohesion: 0.15
Nodes (13): State, failed, hasPlace, lat, lon, nets, offMin, placeCc (+5 more)

### Community 82 - "Schedule Start Reasons"
Cohesion: 0.15
Nodes (13): Start, byHand, offFirst, power, run, why, Why, AllDay (+5 more)

### Community 83 - "Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 84 - "IR Tool Setup and Dependencies"
Cohesion: 0.23
Nodes (10): arduino-cli with rp2040 core, PicoDVI and IRremote (tested versions), Flashing through BOOTSEL and the RP2350 drive, Build and flash screen, --check command-line flag (checks without screens, exit code 0 or 1), Checks screen (can this computer do the job?), 'w': make a profile the default in main/config.h, Status dots (green, yellow, red, grey), When something goes wrong (troubleshooting) (+2 more)

### Community 85 - "IR Tool and Spikes Overview"
Cohesion: 0.26
Nodes (7): IR LED on GP21 (940 nm, anode on pin 27, no resistor), projector_ir terminal tool (teaches the Pico a projector's remote), uv (runs the tool, brings Python, Textual and pyserial), Learning program ir_learning.ino (formerly "bridge"), Out of scope, ir_capture spike: reads the YG300 remote with an IR receiver on GP22, ir_send spike: replays the codes from an IR LED on GP21

### Community 86 - "Settings Page Firmware Rules"
Cohesion: 0.22
Nodes (10): tests/eeprom_dvi_spike and tests/core1reset_flash_spike, komorebi hotspot (captive portal), page_data.h (settings page as bytes, written by settings_page/build.py), portal_core.* (hotspot rules without hardware, host-tested), Settings page (the lamp's own page), wifi_portal.* (join WiFi or hotspot with the settings page), Captive portal (DNS answers every name, unknown addresses redirect to the page), No settings saved: the values in config.h count (+2 more)

### Community 87 - "Controls Host Tests"
Cohesion: 0.19
Nodes (10): Finger, btn, clicks, holds, lastClickAt, lastHoldAt, now, pin (+2 more)

### Community 88 - "Sky Spike Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 89 - "Frame Pipeline Diagram"
Cohesion: 0.30
Nodes (12): Additive blit (stamp sprite, saturate), Once at boot (setup), 16 dapples (random params), Frame pipeline diagram (boot setup and per-frame loop), Entropy seed (16 ADC reads), Every frame loop (~60x per second), Palette + sprite (256 colors, 96px blob), Per-dapple math (position, light, shape) (+4 more)

### Community 90 - "Cage Top Render"
Cohesion: 0.24
Nodes (12): Six brass threaded inserts around a round opening, Green circuit boards inside the cage, Knurled knob protruding behind the cage, Lever-style wire connectors (blue and red levers), Enclosure cage CAD render, top view (cage-04-top), Two round openings in the right top plate, Socket head cap screws fastening the frame, Speaker partly visible at the lower edge (+4 more)

### Community 91 - "Cage Port End Render"
Cohesion: 0.20
Nodes (9): Circuit boards mounted inside the cage, CAD render: side view of the open-lattice cage enclosure, Screw heads protruding from the top and bottom faces, Light grey panel with horizontal slots inside the cage, Threaded fitting with hex nut at the left end of the cage, Truss-patterned side wall with diagonal braces, Cage: end frame (+X end), Pico holder: base (+1 more)

### Community 92 - "Encoder Parameters"
Cohesion: 0.17
Nodes (10): Param, Breeze, Contrast, Density, Warmth, Params, breeze, contrast (+2 more)

### Community 93 - "Schedule Resting Decisions"
Cohesion: 0.20
Nodes (12): decideResting(), RestingGo, Pass, Rest, Start, RestingIn, clock, enabled (+4 more)

### Community 94 - "Local Time Fields"
Cohesion: 0.17
Nodes (12): Local, day, dayNumber, dst, hour, minute, month, name (+4 more)

### Community 95 - "City Table Builder"
Cohesion: 0.24
Nodes (5): choose(), fold(), main(), number(), read_geonames()

### Community 96 - "Exploded Enclosure Render"
Cohesion: 0.31
Nodes (11): 3D Enclosure Render: Assembled and Exploded Views, Enclosure Bottom Plate with Board Supports, Cylindrical Button Plunger through Lid, Translucent Three-Part Device Enclosure, Enclosure Middle Shell with Side Connector Cutout, Raspberry Pi Pico W Style Board, Tactile Push Button, Rotary Encoder Module (+3 more)

### Community 97 - "Enclosure Rules and Workflow"
Cohesion: 0.33
Nodes (10): Heat-set insert M2.5, 4.0 hole (4), Our rules (structure, the look, printed parts, fasteners, in Fusion), Start values: untested wall thickness, clearance and insert hole sizes, cad/assembly_steps.json (step of every part and fastener row), Thirteen cage pictures (cage-01 to cage-13 screenshots), cad/fasteners.json (131 fasteners, one row each), Follow in this order: workflow for changing the cage, cad/guide_model.json (every occurrence of komorebi-box, 737 rows) (+2 more)

### Community 98 - "Buck Converter Fitted"
Cohesion: 0.25
Nodes (11): Black circuit board by the back wall with knurled knob outside, Buck converter module (4R7 inductor, trim pot), Screwed-down buck converter cradle, Blue and red lever distribution block, Enclosure corner with printed floor and side walls, Green controller boards with white connectors, Brass threaded inserts, Lever-nut wire connectors (orange levers) (+3 more)

### Community 99 - "Portal Output Writer"
Cohesion: 0.31
Nodes (5): Out, cap, full, n, p

### Community 100 - "Graphify Project Rules"
Cohesion: 0.31
Nodes (9): graphify skill (.claude/skills/graphify/SKILL.md), /graphify trigger, graphify-out/graph.json knowledge graph, graphify-out/GRAPH_REPORT.md, graphify structural lookups (def, callers, callees, chain, importers, tests, outline), graphify query / path / explain / section, graphify project rules, graphify update . (after modifying code) (+1 more)

### Community 101 - "Mood Button Diagram"
Cohesion: 0.38
Nodes (7): 16 dapples (anchors, sizes, speeds, phases), Debounce (50 ms, edge only), Surprise Me button flow diagram, Engine and palette (unchanged), Entropy re-seed from 16 stirred ADC reads, New deal (fade out, reseed, fade in), Surprise me button (GP6, pin 9 to GND)

### Community 102 - "Cage Frames and Supports Notes"
Cohesion: 0.33
Nodes (8): End frame (Cage: end frame), IR inner block (IR holder: inner block, with the LED), IR outer cap (IR holder: outer cap, with the receiver), Rear frame (Cage: rear frame), Rear frame, port (Cage: rear frame, port), Step 1.2: Controls and IR holder, Step 3: Frames onto the floor, Eight G-code files have supports on

### Community 103 - "Assembly Hero Render"
Cohesion: 0.27
Nodes (10): Enclosure assembly hero render (isometric CAD view), Assembled open-frame device enclosure, Internal electronics boards with button-like controls, Side-mounted round speaker driver, Socket head cap screw fasteners, Brass threaded inserts around the top openings, Top plate with cutouts, two round openings and threaded inserts, Triangulated truss side panel (+2 more)

### Community 104 - "Controls Exploded View"
Cohesion: 0.38
Nodes (10): Red push button with panel nut (callout 2), DC power socket (callout 3), S1 controls exploded assembly diagram, Rotary encoder with knurled knob (callout 1), Hex key driving the M3 screws, IR block (callout 4), IR cap (callout 5), 2x M3x12 socket head screws (callout 6) (+2 more)

### Community 105 - "Frames Exploded View"
Cohesion: 0.42
Nodes (10): Two-piece base plate with threaded inserts, Green circuit board visible through rear frame slot, S3 frames exploded assembly view, End frame with truss cutouts (callout 2), Hex key driving screws from underneath, 8x M3x8 socket head screws (callout 3), Rear frames (callout 1), Red push button on rear frame (+2 more)

### Community 106 - "Terminal Block Exploded View"
Cohesion: 0.31
Nodes (10): Assembly Step 6: Terminal Block Exploded View, DC Barrel Jack on Rear Panel, Mounted Circuit Boards, GDSTIME Brushless DC Fan (24V 0.06A), Enclosure Frame with Brass Threaded Inserts, Hex Key (Allen Wrench), 1x M3x8 Socket Head Screw, Panel-Mount Button on Rear Panel (+2 more)

### Community 108 - "Portal Network List"
Cohesion: 0.22
Nodes (10): Net, open, rssi, ssid, Nets, at, keep, n (+2 more)

### Community 109 - "Checks Screen Screenshot"
Cohesion: 0.29
Nodes (9): Arduino command line (arduino-cli) 1.6.0, IR library (IRremote) 4.7.1, Program on the Pico: learning program, version 3, Connected Pico 2W on cu.usbmodem1131101, PicoDVI library 1.3.2, Port free check, Profiles screen (next step), Pico board support (rp2040) 6.4.0 (+1 more)

### Community 110 - "Blower Exploded View"
Cohesion: 0.42
Nodes (9): Blower Mounting Exploded Assembly Diagram (s1), GDSTIME Brushless DC Blower, 24V (step 3), Blower Bracket (step 1), 2x M3x8 Bracket Screws (step 2), Blower Clamp Bar (step 4), 1x M3x8 Clamp Screw (step 5), Hex Key, Port End Frame (+1 more)

### Community 111 - "Frames Fitted Render"
Cohesion: 0.39
Nodes (9): Split bottom plates with cutouts, cap screws and brass inserts, Two-section rectangular enclosure with slotted front panels, Green circuit board behind front slot (appears to be a Pi Pico), Red momentary push button, Assembly render s3-frames-after: enclosure seen from below, Knurled rotary knob with pointer mark, Round panel socket (possibly DC barrel jack), Small screwed bracket with rectangular opening above knob (+1 more)

### Community 112 - "Buck Cradle Before Render"
Cohesion: 0.33
Nodes (9): Empty buck converter cradle with ribs and screwed-down base, Circled brass heat-set insert on buck mount boss, Green PCBs with white connectors and USB/HDMI-type adapter, Panel-mounted DC barrel jack with solder lugs, Brass heat-set threaded inserts in enclosure frame, Lever wire connectors with blue and red levers, Rear-wall panel-mounted cylindrical component with two blade terminals, Black PCB with pin header on rear wall (+1 more)

### Community 113 - "Wago Exploded View"
Cohesion: 0.39
Nodes (9): 2x M3x8 bracket screws, 1x M3x8 clamp bar screw, GDSTIME 24V 0.06A brushless DC fan, Assembly step S6: Wago exploded view, Enclosure frame with brass threaded inserts, Hex key (Allen wrench), Wago bracket, Wago clamp bar (+1 more)

### Community 114 - "Top Plates Exploded View"
Cohesion: 0.31
Nodes (9): Assembly Step 7: Top Plates Exploded View, Enclosure Truss Frame, Hex Key, 2x M3x8 Screws (seam strap), 13x M3x8 Socket Head Screws (top plates), Mini Projector (inside enclosure), Seam Strap, Brass Threaded Inserts (+1 more)

### Community 115 - "Cage Underside Render"
Cohesion: 0.33
Nodes (7): Chamfered port and access openings in underside, Screwed-on bottom plate with access cutouts, White dome on screwed bracket (possibly sensor lens or diffuser), Cutout exposing green PCB pin header, CAD render: enclosure cage seen from underside, Round speaker on yellow panel at cage side, Central cross-shaped threaded mount boss

### Community 117 - "Profiles Screen Screenshot"
Cohesion: 0.33
Nodes (9): Build komorebi with the profile and flash it (key b), Learning program flashed onto the Pico for Record and Replay (key l), Timed NEC IR sequence: Power 3.0 s, Source 11.0 s, Up 12.5 s, OK 14.0 s after power-on, Power-only profile for a projector that finds HDMI by itself (key o), New profile by recording the remote (key n), Replay the selected profile (key enter), projector_ir Profiles screen (terminal UI), Profile yg300-aliexpress (Power and input) (+1 more)

### Community 119 - "Fritzing Breadboard Diagram"
Cohesion: 0.46
Nodes (8): Fritzing breadboard wiring diagram (wiring_bb), Button wiring: GP5 (pin 7) and physical pin 9 (GP6), DVI wiring: GP12-GP19 plus GND to DVI Sock (D0, CK, D2, D1 pairs), DVI Sock HDMI breakout, Encoder wiring: SW to GP3, DT to GP4, + to 3V3 (pin 36), GND to pin 38, CLK to physical pin 8, Raspberry Pi Pico 2 W, Tactile push button, Rotary encoder module (CLK, DT, SW, +, GND)

### Community 120 - "Floor Exploded View"
Cohesion: 0.50
Nodes (8): Exploded assembly view: floor plate with seam strap and buck tray (s2), Buck tray (step 3), Two-part floor plate with seam, cutouts and threaded inserts, Hex key (Allen wrench), 2x M3x6 socket head screws (step 4), 2x M3x8 socket head screws (step 2), Seam strap (step 1), Brass threaded inserts in floor plate

### Community 121 - "Projector Fitted Render"
Cohesion: 0.43
Nodes (8): Circuit board with pin headers behind the projector, Panel-mount DC barrel socket, DC plug with green screw-terminal adapter at the projector's rear, Open 3D-printed enclosure frame (base with cutouts, side rails), Small HDMI adapter board with ribbon connector on projector rear, Mini projector (white and yellow body, front lens, top buttons), Assembly step 4 render: projector seated in the open enclosure (after), Brass threaded inserts in the top rails

### Community 122 - "Projector Bay Before Render"
Cohesion: 0.29
Nodes (8): Assembly render s4: enclosure before projector install, Black PCB module on side wall, Green carrier PCB with white plug connectors, Small green board with side connector and ribbon-socket adapter, Split printed enclosure frame with threaded inserts, Floor plate mounts, holders and cutouts, Panel-mounted round button or switch, Panel-mounted jack socket

### Community 123 - "Terminal Splitter Render"
Cohesion: 0.32
Nodes (8): Assembly render s6: terminal splitter installed (after), GDSTime 24V 0.06A brushless DC fan, Panel-mount DC power jack on rear wall, 3D-printed enclosure base and frame, Brass threaded inserts and socket head screws, Lever-clamp wire splitter terminal (blue/red levers), Panel-mount button or switch on rear wall, Small PCB module with lens and pin header on rear wall

### Community 124 - "Terminal Bay Before Render"
Cohesion: 0.39
Nodes (8): Panel-mounted DC power jack with solder lugs, Upright circuit board with pin header beside the rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure frame with trussed side wall and vented floor, White-circled threaded insert on the side ledge (step 6 terminal fixing point), Assembly step 6 render: enclosure corner before terminal is fitted, Panel-mounted round component with two terminals (button or switch), Brass threaded inserts in frame bosses

### Community 125 - "Wago Fitted Render"
Cohesion: 0.36
Nodes (8): Small black circuit board mounted on rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure base with mounts and cutouts, Stacked orange-lever wire connectors on side wall, Rear panel jack and round fitting with solder lugs, Assembly step render: Wago splitter block placed in enclosure corner, Brass threaded heat-set inserts, Grey inline Wago-style splitter block with blue and red levers

### Community 126 - "Top Fitted Render"
Cohesion: 0.25
Nodes (8): Assembly Step 7 Render: Top Fitted (after), Small Board with Gold Connector at Projector Port, Green Circuit Board with Pin Header (under top openings), White Mini Projector with Button Panel, Black Socket Head Screws (top perimeter), Side-Facing Speaker in Yellow Block, Brass Threaded Inserts in Top Face, Skeletal Top Frame Plates

### Community 127 - "Front Grill Exploded View"
Cohesion: 0.29
Nodes (8): Assembly Step 8: Front Grill (exploded view), Front Grill, Hex Key, 8x M3x8 Socket Head Screws, Speaker in Yellow Housing, Brass Threaded Inserts, Truss Enclosure Frame, Lever Wire Connectors

### Community 128 - "Cage Blower Render"
Cohesion: 0.39
Nodes (8): Centrifugal blower fan on cage standoffs, Small regulator board with 4R7 inductor and trim pot, Open-frame internal cage with socket head screws, Panel-mount DC barrel jack with solder lugs, DC barrel plug with ribbed strain relief, Right-angle HDMI adapter board (CN-017-UP, CY), CAD render: blower mounted in the enclosure cage, Lever wire connector block (blue and red levers)

### Community 129 - "Cage Rules and Module Ports"
Cohesion: 0.25
Nodes (6): BH1750 light sensor (dome), Cage: floor plate (+X part), Module ports (24 mm opening, four M3 on a 31.82 mm square), Light sensor module: plate, Cage: top plate (+X part), Tripod adapter (Bottom Adapter for Magic Arm Nut)

### Community 130 - "Edit Screen Screenshot"
Cohesion: 0.32
Nodes (7): Escape Discards Changes, Input Keys: Source, Up, OK (NEC 0x00 0x97/0x95/0x9E), Key Table (code, wait, after power-on, note), Power Key (NEC 0x00 0xA8, toggle), Continue to Replay (enter), projector_ir Edit Screen (TUI screenshot), Send Key Now (x)

### Community 131 - "Replay Ready Screenshot"
Cohesion: 0.25
Nodes (6): HDMI OK test picture visual check, Pico as timed IR key sender, projector_ir Replay screen (ready state screenshot), Continue to Save step, Send selected key alone (x), Timed IR key sequence (Power 2.6 s, Source 10.4 s, Up 12.1 s, OK 13.9 s)

### Community 134 - "Blower and Port End Frame Steps"
Cohesion: 0.48
Nodes (7): Blower (bought part, helps the heat sink), DC plug adapter and HDMI plug of the projector, End frame, port (Cage: end frame, port), Step 1.3: Blower on the port end frame, Step 1: On the bench, Step 5: Port end frame, Port bay: 34 mm cavity for plugs and wires

### Community 135 - "Bench Assembly Steps"
Cohesion: 0.33
Nodes (7): Controls: encoder with knob, button, DC socket (held by their own nuts), M2.5 x 5 cap head screw (4, for the Pico), M3 x 8 cap head screw (48), Pico with DVI sock and hat, Pico holder (Pico holder: base), Step 1.1: Pico and rear frame, Tools: hex keys 2.5 mm and 2 mm, camera screw tool, spanner or pliers, soldering iron with insert tips

### Community 136 - "Rear Assembly Render"
Cohesion: 0.57
Nodes (7): Rear assembly render (3D view of inner side with labelled parts and ringed fastener positions), Dashed-ringed hole positions, mainly along the lower rail, IR block (block on the upper rail beside the port openings), Pico holder, Port rear frame (left section with round port openings), Rear frame (right section with ventilation-style slots), Solid-ringed brass inserts on upper rail, IR block and Pico holder

### Community 137 - "Controls Fitted Render"
Cohesion: 0.29
Nodes (7): S1 Controls Assembly Render (After), Control panel plate with slotted openings, Black knurled rotary knob, Red push button with hex nut, Round panel-mounted socket, Socket head screws in side bosses, Brass threaded inserts in top ledge

### Community 138 - "Pico Exploded View"
Cohesion: 0.48
Nodes (7): S1 Pico Exploded Assembly View, 4x M2.5x5 Screws (callout 3), 2x M3x8 Screws (callout 5), Pico board (callout 2), Pico Holder (callout 1), Rear Frame (callout 4), Brass Threaded Inserts in Rear Frame

### Community 139 - "Projector Exploded View"
Cohesion: 0.52
Nodes (7): Camera Screw (step 4 item 4), DC Barrel Plug with Screw Terminals (step 4 item 3), Assembly Step 4: Projector Exploded View, Printed Enclosure Frame, HDMI Plug Adapter Board (step 4 item 2), Panel-Mount DC Jack, Mini Projector (step 4 item 1)

### Community 140 - "Port End Before Render"
Cohesion: 0.33
Nodes (7): Enclosure base plates with cutouts, screw holes and round feet, Three circled holes along the plate edge at the port end, Mini projector (port end with USB, card slot, DC jack and vents), End panel with panel-mount jack and circuit boards, Assembly render s5: port end, before (underside view), Ribbon connector adapter plugged into the projector, Green screw terminal adapter at the projector port end

### Community 141 - "Buck Converter Exploded View"
Cohesion: 0.52
Nodes (7): Buck converter board (callout 1), Printed buck converter cradle in enclosure, Clamp bar (callout 2), Socket head clamp screw, Assembly step 6: buck converter exploded view, Brass heat-set threaded insert, Hex key (Allen wrench)

### Community 142 - "Wago Before Render"
Cohesion: 0.38
Nodes (7): White circle callouts around the splitter, GDSTIME 24V 0.06A brushless DC fan, 3D-printed enclosure chassis with fan and connector seats, Rear-panel jack and button with solder terminals, Assembly render s6: WAGO splitter, before view, Brass threaded inserts in enclosure frame, WAGO-style lever splitter connector (2 in, 4 out, blue/red levers)

### Community 143 - "Underside Modules Exploded View"
Cohesion: 0.43
Nodes (7): Assembly Step 9: Underside Modules Exploded View, Light Sensor Module, Sensor Plate, 2x M3x12 and 2x M3x8 Screws, Brass Threaded Inserts in Enclosure Underside, Tripod Adapter, 4x M3x6 Screws

### Community 144 - "Cage Bay Render"
Cohesion: 0.43
Nodes (7): CAD render: cage bay without top plate, Cage enclosure with slotted side walls, Electronics and connectors beside projector, GDSTIME brushless DC fan, Knurled rotary knob on side wall, Mini projector in bay (white and yellow body, button row), Red push button on side wall

### Community 145 - "Label Placement Geometry"
Cohesion: 0.33
Nodes (3): beyond(), crosses(), place_label()

### Community 146 - "Place Info Record"
Cohesion: 0.29
Nodes (6): Info, cc, lat, lon, name, SkyClient

### Community 147 - "WiFi Credentials Record"
Cohesion: 0.33
Nodes (7): checksum(), WifiRec, check, magic, pass, ssid, wifiRecRead()

### Community 148 - "Zone Change Record"
Cohesion: 0.29
Nodes (7): Change, at, day, kind, month, wday, week

### Community 149 - "Sky Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 150 - "Host Test Runners"
Cohesion: 0.29
Nodes (5): schedule_host: host-side tests for main/schedule_core and the button (5302 checks), sky_host: host-side tests for main/sky_core (54 checks), run.sh script, open_meteo_404.html fixture (Open-Meteo "Not Found" error body), run.sh script

### Community 151 - "Sky Spike Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 152 - "Modules Assembly Step"
Cohesion: 0.53
Nodes (5): Light sensor (dome out, in a module port), M3 x 12 cap head screw (4, through a module and a plate), Sensor module plate (Light sensor module: plate), Step 9: Modules, Tripod adapter (Bottom Adapter for Magic Arm Nut)

### Community 153 - "Floor Before Render"
Cohesion: 0.47
Nodes (6): Dashed-ringed positions on the smaller floor piece, Floor plate cutouts (octagonal openings, round holes, slots), Enclosure floor plate CAD render with ringed hole positions (before), Solid-ringed insert positions flanking the seam, Brass threaded inserts in floor plate, Two-piece floor plate split by a seam

### Community 154 - "Port End Fitted Render"
Cohesion: 0.40
Nodes (6): CAD render: assembled enclosure seen from below and one side, Base plates with cutouts, screw heads and brass insert holes, Electronics bay with brackets and a green circuit board, Threaded panel-mount connector with hex nut at the end wall, Mini projector body with port face, vents and speaker, Side wall with diagonal truss-style openings

### Community 155 - "Port End Exploded View"
Cohesion: 0.47
Nodes (6): Assembly Step 5: Port End Frame Exploded View, Enclosure Base Plate, Hex Key (Allen Wrench), 3x M3x8 Socket Head Screws, Port End Frame, Projector Unit

### Community 156 - "Top Before Render"
Cohesion: 0.40
Nodes (6): Assembly step 7 render: open top with threaded inserts circled (s7-top-before.png), Upright circuit boards beside the projector, Dark enclosure frame with lattice-braced end wall, Small HDMI adapter boards with flat-cable connectors, Yellow and white mini projector inside the enclosure, Brass threaded inserts in the top rim (13 circled)

### Community 157 - "Grill Fitted Render"
Cohesion: 0.40
Nodes (6): Assembly render s8: enclosure after grill panel fitted, Yellow-faced module with large round aperture (speaker or lens), Slotted grill side panel (rows of chamfered vent slots), Socket head screws joining the panels, Top plate with two large round openings and threaded inserts, Truss-pattern open frame walls and top

### Community 158 - "Underside Modules Fitted Render"
Cohesion: 0.47
Nodes (6): Underside base plate with openings, White hemispherical dome module (likely motion sensor lens), Assembly step 9 render: underside with modules fitted (after), Socket head screws fastening plates and modules, Speaker in yellow side panel, Four-lug mount boss with central threaded hole

### Community 159 - "Cage Front-Right Render"
Cohesion: 0.33
Nodes (6): CAD render: enclosure cage, front-right view, Green circuit board at right end of cage, Panels joined with socket head screws, Yellow box with round speaker driver, Top plate with round openings and small mounting holes, Open truss-pattern cage frame

### Community 160 - "Cage Rear-Left Render"
Cohesion: 0.33
Nodes (5): Internal Electronics (boards and yellow and white components), Knurled Rotary Knob, Red Push Button, Cage Enclosure CAD Render (rear-left view), Round Panel Socket (likely power jack)

### Community 161 - "Cage WAGO Holder Render"
Cohesion: 0.40
Nodes (6): Enclosure internal cage frame, CY CN-017-UP HDMI adapter board, White lever-nut distribution block (blue and red levers), Cage render 10: WAGO holder (CAD close-up), WAGO 221 lever connectors (x4, orange levers), WAGO holder bracket

### Community 162 - "Top Plate Part Render"
Cohesion: 0.33
Nodes (6): Top plate: large chamfered rectangular window, Top plate: two cutouts split by a diagonal rib, Top plate: two chamfered slots along one edge, Top plate: two large round openings, each with small holes around it, Top plate: small through-holes around perimeter, Top Plate (p03) isometric CAD render

### Community 163 - "Fade States"
Cohesion: 0.33
Nodes (6): FadeState, Dark, Idle, In, Out, SighOut

### Community 164 - "Location Fields"
Cohesion: 0.33
Nodes (6): Location, city, lat, lon, utc_offset_s, valid

### Community 165 - "Offset Range Fields"
Cohesion: 0.33
Nodes (6): OffsetRanges, breeze, contrast, density, exposure, warmth

### Community 166 - "Offset Fields"
Cohesion: 0.33
Nodes (6): Offsets, breeze, contrast, density, exposure, warmth

### Community 167 - "Build Done Screenshot"
Cohesion: 0.40
Nodes (5): arduino-cli compile for rp2040:rp2040:rpipico2w, builds/komorebi_yg300-kleinanzeigen.uf2, projector_ir block in main/config.h, Profile yg300-kleinanzeigen (YG300 mini projector), projector_ir TUI: Build and flash screen (build done)

### Community 168 - "Record Screen Screenshot"
Cohesion: 0.33
Nodes (5): Edit Screen (next step after recording), "HDMI OK" Test Picture, NEC IR Codes (Power 0xA8, Source 0x97, Up 0x95, OK 0x9E), Profiles Screen, projector_ir Record Screen (TUI screenshot)

### Community 169 - "Printed Holders Figure"
Cohesion: 0.60
Nodes (5): Blower bracket, Buck tray, Assembly figure: printed holders (blower bracket, Wago bracket, buck tray), Brass threaded insert (circled on each holder), Wago bracket

### Community 170 - "Blower Fitted Render"
Cohesion: 0.60
Nodes (5): Assembly render: S1 blower after installation, GDSTIME 24V brushless DC blower fan, Blower mount: cradle and screwed tabs, Brass threaded inserts in frame flanges, 3D-printed truss frame panel

### Community 171 - "Pico Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render: step 1, Pico mounted (after), Raspberry Pi Pico board (mounted), Screw heads on plate face, Slotted enclosure plate with rectangular openings, Brass threaded inserts (three in side ledge)

### Community 172 - "Pico Before Render"
Cohesion: 0.50
Nodes (4): Assembly Step Render: Slotted Enclosure Plate with Marked Positions, Protruding Posts on Inner Face, Slotted Enclosure Plate, Brass Threaded Inserts (three visible on top ledge)

### Community 173 - "Floor Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render s2: enclosure floor after step (seen from underneath), Floor cutouts (octagonal openings, round holes, slots), Small strap bridging the floor seam, held by two socket-head screws, Brass threaded inserts fitted in the floor, Two-piece floor plate with centre seam

### Community 174 - "Frames Before Render"
Cohesion: 0.40
Nodes (5): Assembly render: underside of two-part plate with eight holes circled, Eight circled holes along the plate edges, Small bridge piece screwed across the plate seam with two socket screws, Brass threaded inserts in the plate underside, Two-part flat plate with cutouts and a seam (seen from below)

### Community 175 - "Grill Before Render"
Cohesion: 0.50
Nodes (5): Assembly step 8 render: enclosure before the grill is fitted, Open truss enclosure frame with screwed panels, Front fixing points (four top, four bottom, circled), Lever wire connectors (blue and red levers), Mini projector (grey and yellow, front lens)

### Community 176 - "Modules Before Render"
Cohesion: 0.50
Nodes (5): Screwed base panels with cutouts, Module mounting points (eight circled holes), Step 9 render: underside before modules are fitted, Speaker in enclosure side, Brass threaded inserts

### Community 177 - "Cage Buck Tray Render"
Cohesion: 0.60
Nodes (5): Cage render 07: buck converter tray (CAD view), Buck tray with corner brackets locating the board edges, Brass threaded inserts in the cage, Buck converter module (4R7 inductor, trimpot, 8-pin regulator IC), Socket head cap screws holding the tray tabs

### Community 178 - "Buck Tray Part Render"
Cohesion: 0.40
Nodes (5): L-shaped corner brackets locating the board, P13 Buck Converter Tray (3D part render), Raised block with hole at one end of tray, Chamfered screw mounting tabs, Parallel support ribs on tray floor

### Community 179 - "Blower Bracket Part Render"
Cohesion: 0.40
Nodes (5): P16 Blower Bracket (CAD render), Raised corner boss with hole, Open forked cradle frame, Lipped side wall, Two-hole screw-down foot with gusseted stem

### Community 180 - "Place Source Kinds"
Cohesion: 0.40
Nodes (5): Source, Config, Network, Unit, Unknown

### Community 181 - "Schedule Key Actions"
Cohesion: 0.40
Nodes (5): KeyAction, EndRun, None, Restart, Settings

### Community 182 - "Sky Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 183 - "Sky Spike Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 184 - "End Frames Figure"
Cohesion: 0.83
Nodes (4): End frame (trussed, flanged top and bottom), Assembly render: the two I-shaped end frames, Ringed hole positions (solid and dotted markers), Port end frame (trussed, with extra holes along lower flange)

### Community 185 - "Floor Plates Figure"
Cohesion: 0.83
Nodes (4): Assembly Figure I: Floor Plates (isometric render), Floor plate, Ring markers on holes (solid and dashed), Port floor plate

### Community 186 - "Top Plates Figure"
Cohesion: 1.00
Nodes (4): Assembly render: top plates with highlighted holes, Twelve highlighted holes across the top plates, Port top plate, Top plate

### Community 187 - "Blower Before Render"
Cohesion: 0.67
Nodes (4): Assembly render: s1 blower, before (truss frame with two insert positions circled), Highlighted blower mounting inserts (two, lower flange), Brass threaded inserts in frame flanges, Truss frame part with upper and lower flanges

### Community 188 - "Controls Before Render"
Cohesion: 0.50
Nodes (4): Control panel plate with chamfered slots and round holes, Assembly render: s1 controls, before (bare control panel), White circle markers at both ends of the upper-left slot, Brass threaded inserts in the panel's rear flange

### Community 189 - "Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor Plate Through Cutouts (two large round, chamfered windows, long slot, short rounded slot), P01 Floor Plate (enclosure part render), Floor Plate Raised Upright Tab, Floor Plate Small Round Holes

### Community 190 - "Port Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor plate chamfered cutouts (three small, one large), P02 Floor Plate (port) CAD render, Floor plate round through-holes along edges, Floor plate upright ribs (two raised tabs)

### Community 191 - "Rear Frame Part Render"
Cohesion: 0.50
Nodes (4): Central chamfered rectangular cutout, Elongated chamfered slots in rear plate, P07 Rear Frame (CAD render of enclosure part), Top and bottom flanges with three holes each

### Community 192 - "Port Rear Frame Part Render"
Cohesion: 0.50
Nodes (4): Rear Frame Elongated Slots, P08 Rear Frame (Port) CAD Render, Rear Frame Round Port Openings (three holes in recessed panel), Rear Frame Flange Rails with Screw Holes

### Community 193 - "Light Sensor Plate Part Render"
Cohesion: 0.50
Nodes (4): Chamfered Square Plate Outline, Four Corner Mounting Holes (light sensor plate), P22 Light Sensor Plate (CAD render), Stepped Central Bore (light sensor plate)

### Community 194 - "Sky Job Kinds"
Cohesion: 0.50
Nodes (4): Job, Location, None, Weather

### Community 195 - "Sky Spike Job Kinds"
Cohesion: 0.50
Nodes (4): Job, Location, None, Weather

### Community 196 - "Captive Portal Sign-in Screenshot"
Cohesion: 0.67
Nodes (3): Phone screenshot: Android 'Sign in to Wi-Fi network' notification for komorebi, Captive portal sign-in notification (Android System), komorebi Wi-Fi hotspot

### Community 197 - "Port End Frame Part Render"
Cohesion: 0.67
Nodes (3): P06 End Frame Port (CAD render of enclosure part), Top and bottom mounting flanges with screw holes, Open truss lattice (three triangulated bays)

## Ambiguous Edges - Review These
- `Green circuit board behind front slot (appears to be a Pi Pico)` → `Round panel socket (possibly DC barrel jack)`  [AMBIGUOUS]
  enclosure/assets/assembly/s3-frames-after.png · relation: conceptually_related_to
- `Rear panel jack and round fitting with solder lugs` → `Grey inline Wago-style splitter block with blue and red levers`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-wago-after.png · relation: shares_data_with
- `Small regulator board with 4R7 inductor and trim pot` → `Lever wire connector block (blue and red levers)`  [AMBIGUOUS]
  enclosure/assets/cage-09-blower.png · relation: conceptually_related_to
- `Small regulator board with 4R7 inductor and trim pot` → `Panel-mount DC barrel jack with solder lugs`  [AMBIGUOUS]
  enclosure/assets/cage-09-blower.png · relation: shares_data_with
- `01 Cage floor plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `03 Cage top plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `DC Barrel Plug with Screw Terminals (step 4 item 3)` → `Panel-Mount DC Jack`  [AMBIGUOUS]
  enclosure/assets/assembly/s4-projector-exploded.png · relation: conceptually_related_to
- `White circle callouts around the splitter` → `Brass threaded inserts in enclosure frame`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-wago-before.png · relation: references
- `Dashed-ringed positions on the smaller floor piece` → `Solid-ringed insert positions flanking the seam`  [AMBIGUOUS]
  enclosure/assets/assembly/s2-floor-before.png · relation: conceptually_related_to
- `Quick Kit 2024 editions, incl. Quick Kit Mini (Doscher, 2023)` → `Principle 7: Air gaps (nothing sits in front of a vent)`  [AMBIGUOUS]
  enclosure/DESIGN_LANGUAGE.md · relation: cites
- `Clear domed LED (likely IR emitter)` → `Small board with resistors R1, R2, R3`  [AMBIGUOUS]
  enclosure/assets/cage-13-ir-holder-inside.png · relation: shares_data_with
- `Raspberry Pi Pico board (mounted)` → `Screw heads on plate face`  [AMBIGUOUS]
  enclosure/assets/assembly/s1-pico-after.png · relation: conceptually_related_to
- `Speaker partly visible at the lower edge` → `Enclosure cage CAD render, top view (cage-04-top)`  [AMBIGUOUS]
  enclosure/assets/cage-04-top.png · relation: references
- `Side-mounted round speaker driver` → `Yellow block behind the speaker (possibly speaker housing or battery)`  [AMBIGUOUS]
  enclosure/assets/assembly/hero.png · relation: conceptually_related_to
- `DC Barrel Jack on Rear Panel` → `Lever Terminal Block (blue and red levers)`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-terminal-exploded.png · relation: shares_data_with

## Knowledge Gaps
- **642 isolated node(s):** `clock`, `enabled`, `inside`, `window`, `BUF` (+637 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 941 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **15 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Building the cage (ASSEMBLY.md build guide)` connect `Cage Assembly Steps and Parts` to `Blower and Port End Frame Steps`, `Bench Assembly Steps`, `Rear Assembly Render`, `Controls Fitted Render`, `Pico Exploded View`, `Projector Exploded View`, `Port End Before Render`, `Buck Converter Exploded View`, `Wago Before Render`, `Underside Modules Exploded View`, `Print Profiles and Plates`, `Modules Assembly Step`, `Floor Before Render`, `Port End Fitted Render`, `Port End Exploded View`, `Top Before Render`, `Grill Fitted Render`, `Underside Modules Fitted Render`, `Projector Cage Design Review`, `Top Plate Part Render`, `Design Principles in Assembly`, `Printed Holders Figure`, `Blower Fitted Render`, `Pico Fitted Render`, `Pico Before Render`, `Floor Fitted Render`, `Inserts and Print Files`, `Frames Before Render`, `Grill Before Render`, `Modules Before Render`, `Buck Tray Part Render`, `Blower Bracket Part Render`, `End Frames Figure`, `Floor Plates Figure`, `Top Plates Figure`, `Blower Before Render`, `Controls Before Render`, `Floor Plate Part Render`, `Port Floor Plate Part Render`, `Rear Frame Part Render`, `Port Rear Frame Part Render`, `Light Sensor Plate Part Render`, `Port End Frame Part Render`, `Front Grill and Air Gaps`, `Fusion Picture Workflow`, `Cage Working Notes`, `Enclosure Rules and Workflow`, `Buck Converter Fitted`, `Cage Frames and Supports Notes`, `Assembly Hero Render`, `Controls Exploded View`, `Frames Exploded View`, `Terminal Block Exploded View`, `Blower Exploded View`, `Frames Fitted Render`, `Buck Cradle Before Render`, `Wago Exploded View`, `Top Plates Exploded View`, `Floor Exploded View`, `Projector Fitted Render`, `Projector Bay Before Render`, `Terminal Splitter Render`, `Terminal Bay Before Render`, `Wago Fitted Render`, `Top Fitted Render`, `Front Grill Exploded View`?**
  _High betweenness centrality (0.253) - this node is a cross-community bridge._
- **What connects `clock`, `enabled`, `inside` to the rest of the system?**
  _642 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Cage CAD Builder` be split into smaller, more focused modules?**
  _Cohesion score 0.08461131676361713 - nodes in this community are weakly interconnected._
- **Why does `Enclosure README (index of the printed open cage)` connect `Print Profiles and Plates` to `Cage CAD Builder`, `Enclosure Rules and Workflow`, `Cage Assembly Steps and Parts`, `Assembly Picture Annotator`, `Guide Shot Builder`, `Front Grill and Air Gaps`, `Bench Assembly Steps`, `Fusion Picture Workflow`, `Inserts and Print Files`, `Cage Working Notes`, `Project Readme Overview`, `Enclosure Design Language`, `Cage Seams and Print Constraints`?**
  _High betweenness centrality (0.168) - this node is a cross-community bridge._
- **Should `Settings Page Script` be split into smaller, more focused modules?**
  _Cohesion score 0.11320754716981132 - nodes in this community are weakly interconnected._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Green circuit board behind front slot (appears to be a Pi Pico)` and `Round panel socket (possibly DC barrel jack)`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **What is the exact relationship between `Rear panel jack and round fitting with solder lugs` and `Grey inline Wago-style splitter block with blue and red levers`?**
  _Edge tagged AMBIGUOUS (relation: shares_data_with) - confidence is low._