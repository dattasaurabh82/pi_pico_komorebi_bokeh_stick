# Graph Report - pi_pico_komorebi  (2026-12-22)

## Corpus Check
- 1 files · ~176,650 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 2949 nodes · 5765 edges · 205 communities (191 shown, 14 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 685 edges (avg confidence: 0.87)
- Token cost: 78,598 input · 0 output

## Community Hubs (Navigation)
- Settings Page Script
- Cage Assembly Steps and Parts
- Cage CAD Builder
- Sky Vector Computation
- WiFi Portal Firmware
- Sky Spike Client
- IR Replay Screen
- Settings Page Phone Screenshots
- Settings Record Core
- Wiring Card and Breadboard
- Evening Schedule Spec
- Guide Shot Builder
- Settings Page Guide
- Sky Client Interface
- Print Profiles and Plates
- Schedule Runtime
- Time Zone Conversion
- IR Profiles Model
- Projector IR Screens
- Schedule State Machine
- IR Build Screen and Config Block
- IR Record Screen
- IR Edit Screen
- Schedule Host Tests
- Host Test Suites
- Sky Place Setting
- Pico Serial Link
- Readme Build, Flash and Wiring
- Renderer Architecture
- Assembly Picture Annotator
- Tests Readme and Flash Script
- Time Zone Table Builder
- Flash Storage and Save
- Annotation Sheet Drawing
- Komorebi Engine
- IR Tool and Spikes Overview
- Firmware Build and Flash
- IR Checks Screen
- Design Principles in Assembly
- Projector IR Checks
- IR Holder Renders
- Rotary Encoder and Arduino Fakes
- Fusion Scripts and Fastener Placement
- Portal Host Tests
- Cage Port End Render
- Portal Save Validation
- Place Storage
- Projector IR Tool Spec
- Inserts and Print Files
- Sky Client Jobs
- Dapple State
- Settings Page Mock Lamp
- Enclosure Design Language
- Settings Page Build Script
- Settings Page Checks
- IR Record and Replay Screenshots
- Guide Shot Geometry Helpers
- Flash Script and IR Decisions Log
- Encoder Parameters
- Portal Form Fields
- IR Profile Data and Codes
- IR Save Screen
- Wiring Diagram
- Cage WAGO Holder and Boards
- Fusion Script Routines
- Cage Working Notes
- Sky Spike Jobs
- Sky Client Status
- Projector IR Control
- Front Grill and Air Gaps
- Label Placement Geometry
- Cage Rules and Module Ports
- Portal Closer Timer
- Portal Core Types
- Portal Save Outcomes
- Edit Screen Dialogs
- Controls Host Tests
- Portal State
- Schedule Start Reasons
- Weather Fields
- Sky-Answering Lamp Model
- Sky Spike Weather Fields
- Frame Pipeline Diagram
- Cage Top Render
- Cage Design and Assembly Order
- Local Time Fields
- IR Profiles Screen
- City Table Builder
- Exploded Enclosure Render
- Enclosure Rules and Workflow
- Buck Converter Fitted
- Click Button Events
- Portal Output Writer
- Graphify Project Rules
- Mood Button Diagram
- Cage Frames and Supports Notes
- Assembly Hero Render
- Controls Exploded View
- Frames Exploded View
- Terminal Block Exploded View
- Render and Projector Headers
- Portal Network List
- Checks Screen Screenshot
- Blower Exploded View
- Frames Fitted Render
- Buck Cradle Before Render
- Wago Exploded View
- Top Plates Exploded View
- Cage Underside Render
- Schedule Start State Fields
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
- Place Info Record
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
- Cage Front Grill Render
- Place Record Fields
- WiFi Credentials Record
- Zone Change Record
- Sky Core Sun Position
- Sky Vector Fields
- IR Build Screenshot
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
- Top Plate Part Render
- Fade States
- Location Fields
- Offset Range Fields
- Offset Fields
- Build Done Screenshot
- Record Screen Screenshot
- Settings Page Look and Build Rules
- Sky Spike Location Type
- Sky Spike Offset Ranges
- Sky Spike Offsets Type
- Printed Holders Figure
- Blower Fitted Render
- Pico Fitted Render
- Pico Before Render
- Floor Fitted Render
- Frames Before Render
- Grill Before Render
- Modules Before Render
- Cage Buck Tray Render
- Cage Front Grill Slots Render
- Blower Bracket Part Render
- Place Source Kinds
- Render Passes
- Sky Job States
- IR Save Screenshot
- Portal Old Credentials Test
- Sky Spike Job States
- End Frames Figure
- Floor Plates Figure
- Top Plates Figure
- Blower Before Render
- Controls Before Render
- Floor Plate Part Render
- Port Floor Plate Part Render
- Port Rear Frame Part Render
- Light Sensor Plate Part Render
- Sky Job Kinds
- Sky Spike Job Kinds
- Captive Portal Sign-in Screenshot
- Front Grill Slots Part
- Pico Holder Part
- Sky Client Network Hooks
- Portal Host Test Runner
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
- `The firmware checks everything again (400 with the wrong field's name)` --references--> `checkSave()`  [INFERRED]
  settings_page.md → main/portal_core.cpp
- `Changes to main/ (protocol-generic sending and the markers)` --references--> `send()`  [INFERRED]
  projector_ir/SPEC.md → main/projector.cpp
- `Off time sequence (fade out, projector off presses, restart into Resting)` --references--> `offBusy()`  [EXTRACTED]
  evening_schedule.md → main/projector.cpp
- `NTP at every switch-on and every start of Running` --references--> `clockAfterBoot()`  [EXTRACTED]
  evening_schedule.md → main/schedule.cpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Assembly picture pipeline: build scenes, take raw pictures in Fusion, draw the marks** — enclosure_cad_build_guide_shots, enclosure_cad_fusion_guide_shots, enclosure_cad_annotate_assembly, enclosure_cad_readme_komorebi_assembly_guide [EXTRACTED 1.00]
- **Boot-time precomputation** — assets_frame_pipeline_entropy_seed, assets_frame_pipeline_palette_sprite, assets_frame_pipeline_vignette_tables, assets_frame_pipeline_dapples [EXTRACTED 1.00]
- **Per-frame render flow** — assets_frame_pipeline_wind, assets_frame_pipeline_per_dapple_math, assets_frame_pipeline_additive_blit, assets_frame_pipeline_vignette_pass, assets_frame_pipeline_swap_vsync_flip [EXTRACTED 1.00]
- **Surprise-me press to fresh constellation pipeline** — assets_mood_button_surprise_me, assets_mood_button_debounce, assets_mood_button_new_deal, assets_mood_button_fresh_constellation [EXTRACTED 1.00]
- **Lamp tab sections: hours, weekends, time zone, sky, save** — assets_settings_page_phone_lamp_1_wifi_lamp_tabs, assets_settings_page_phone_lamp_1_hours_window, assets_settings_page_phone_lamp_1_weekends_window, assets_settings_page_phone_lamp_1_time_zone_window, assets_settings_page_phone_lamp_1_sky_window, assets_settings_page_phone_lamp_1_save_settings_window [EXTRACTED 1.00]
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
- **Records sharing the last flash sector (one EEPROM size of 512)** — settings_page_record_kom1, settings_page_record_plc1, settings_page_record_set1, settings_page_record_try1, settings_page_eeprom_size_512, settings_page_record_magic_and_checksum [EXTRACTED 1.00]
- **Settings page HTTP protocol between phone and lamp** — settings_page_captive_portal, settings_page_get_root, settings_page_get_state, settings_page_post_alive, settings_page_post_scan, settings_page_post_save, settings_page_post_close [EXTRACTED 1.00]
- **Place resolution: stored on the unit, fixed in config.h, then the network** — sky_place_eeprom_place_record, sky_place_sky_place_fixed, sky_place_ip_api, sky_place_setplace [EXTRACTED 1.00]
- **Surprise Me button flow** — assets_mood_button_surprise_me, assets_mood_button_debounce, assets_mood_button_new_deal, assets_mood_button_fresh_constellation [EXTRACTED 1.00]
- **Power distribution and wiring in enclosure corner** — enclosure_assets_assembly_s6_wago_after_wago_splitter, enclosure_assets_assembly_s6_wago_after_lever_connectors, enclosure_assets_assembly_s6_wago_after_cooling_fan, enclosure_assets_assembly_s6_wago_after_rear_panel_connectors [INFERRED 0.65]
- **Cage parts printed as a main piece plus a 'port' piece** — enclosure_3d_printing_01_cage_floor_plate_print_sheet, enclosure_3d_printing_02_cage_floor_plate_port_print_sheet, enclosure_3d_printing_03_cage_top_plate_print_sheet, enclosure_3d_printing_04_cage_top_plate_port_print_sheet, enclosure_3d_printing_05_cage_end_frame_print_sheet, enclosure_3d_printing_06_cage_end_frame_port_print_sheet, enclosure_3d_printing_07_cage_rear_frame_print_sheet, enclosure_3d_printing_08_cage_rear_frame_port_print_sheet, enclosure_3d_printing_09_cage_seam_strap_x2_print_sheet [INFERRED 0.75]
- **Internal component holders, parts 13 to 22, sliced in one batch** — enclosure_3d_printing_13_buck_converter_holder_tray_print_sheet, enclosure_3d_printing_14_buck_converter_holder_clamp_bar_print_sheet, enclosure_3d_printing_15_terminal_block_holder_clamp_bar_print_sheet, enclosure_3d_printing_16_blower_holder_bracket_print_sheet, enclosure_3d_printing_17_blower_holder_clamp_bar_print_sheet, enclosure_3d_printing_18_wago_holder_bracket_print_sheet, enclosure_3d_printing_19_wago_holder_clamp_bar_print_sheet, enclosure_3d_printing_20_ir_holder_inner_block_print_sheet, enclosure_3d_printing_21_ir_holder_outer_cap_print_sheet, enclosure_3d_printing_22_light_sensor_module_plate_print_sheet [INFERRED 0.75]
- **Power section of the enclosure** — enclosure_assets_assembly_s6_buck_after_buck_converter, enclosure_assets_assembly_s6_buck_after_panel_round_jack, enclosure_assets_assembly_s6_buck_after_distribution_block, enclosure_assets_assembly_s6_buck_after_lever_connectors [INFERRED 0.75]
- **Pico mounted to slotted plate with fasteners** — enclosure_assets_assembly_s1_pico_after_pico_board, enclosure_assets_assembly_s1_pico_after_slotted_plate, enclosure_assets_assembly_s1_pico_after_screws [INFERRED 0.75]
- **Power path at the projector's rear** — enclosure_assets_assembly_s4_projector_after_dc_barrel_socket, enclosure_assets_assembly_s4_projector_after_dc_plug_adapter, enclosure_assets_assembly_s4_projector_after_mini_projector [INFERRED 0.75]
- **Settings that decide when the lamp is on and which sky it follows** — assets_settings_page_phone_lamp_2_on_off_time_window, assets_settings_page_phone_lamp_1_weekends_window, assets_settings_page_phone_lamp_2_time_zone_window, assets_settings_page_phone_lamp_2_sky_window, assets_settings_page_phone_lamp_2_save_settings_window [INFERRED 0.85]
- **Post-save confirmation state of the settings page** — assets_settings_page_phone_saved_status_dot_green, assets_settings_page_phone_saved_saved_window, assets_settings_page_phone_saved_restart_message [INFERRED 0.85]
- **Path-titled windows that make up the terminal look** — assets_settings_page_phone_wifi_page_header, assets_settings_page_phone_wifi_wifi_window, assets_settings_page_phone_wifi_save_settings_window, assets_settings_page_phone_wifi_terminal_look [INFERRED 0.85]
- **WiFi credentials form: pick a scanned network, give or keep its password, save** — assets_settings_page_phone_wifi_network_dropdown, assets_settings_page_phone_wifi_password_field, assets_settings_page_phone_wifi_show_password_checkbox, assets_settings_page_phone_wifi_scan_again_button, assets_settings_page_phone_wifi_save_button [INFERRED 0.85]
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
- **Two hard-won facts: WiFi, flash and video on one Pico** — readme_flash_rule, readme_wifi_traffic_rule, readme_sigh, readme_watchdog_scratch_registers, readme_flash_dvi_spikes, readme_sky_spike [EXTRACTED 1.00]
- **Sky sources: free services the lamp learns the sky from** — readme_open_meteo, readme_ntp, readme_ip_api, readme_main_config_h, readme_lamp_that_answers_the_sky [EXTRACTED 1.00]
- **Per-projector firmware variants (YG300 AliExpress vs Kleinanzeigen)** — readme_ready_made_firmware, readme_komorebi_yg300_aliexpress_uf2, readme_komorebi_yg300_kleinanzeigen_uf2, readme_projector_select_input, readme_projector_off_presses, readme_yg300_projector [INFERRED 0.85]

## Communities (205 total, 14 thin omitted)

### Community 0 - "Settings Page Script"
Cohesion: 0.08
Nodes (59): One accent, green; red for errors only, amber for what is not saved, alive(), ask(), askState(), choose(), chosen(), clearErrors(), clockIn() (+51 more)

### Community 1 - "Cage Assembly Steps and Parts"
Cohesion: 0.04
Nodes (53): Building the cage (ASSEMBLY.md build guide), Step pictures: before, exploded, after, with solid and dashed rings, F1 M3x8 screw (part render: black cylinder-head screw, threaded shank), f2-m3x12 part render: black M3x12 cylindrical-head screw, M3x6 cylindrical-head screw (part render, f3), F4 M2.5x5 Socket Head Screw (part render), M3 brass threaded insert (knurled, heat-set style), F5 M3 threaded insert part render (CAD view) (+45 more)

### Community 2 - "Cage CAD Builder"
Cohesion: 0.11
Nodes (35): _appearance(), buck_tray(), chamfer_edge(), cut(), cut_ports(), cyl(), derived(), end_frame() (+27 more)

### Community 3 - "Sky Vector Computation"
Cohesion: 0.10
Nodes (36): clamp01(), computeVector(), decay(), deg(), findKey(), jsonNumber(), jsonObject(), jsonString() (+28 more)

### Community 4 - "WiFi Portal Firmware"
Cohesion: 0.08
Nodes (25): clearTry(), drop(), End, Closed, Open, Saved, feed(), handleAlive() (+17 more)

### Community 5 - "Sky Spike Client"
Cohesion: 0.06
Nodes (24): SkyClient, BUF, client_, consecFail_, downSinceMs_, due_, ipHost_, ipPath_ (+16 more)

### Community 6 - "IR Replay Screen"
Cohesion: 0.09
Nodes (3): ReplayScreen, second(), seconds()

### Community 7 - "Settings Page Phone Screenshots"
Cohesion: 0.07
Nodes (37): Phone screenshot: komorebi settings page, lamp tab, Captive portal sign-in view ("Sign in to komorebi", 192.168.4.1), ~/hours/ window: on from 04:00 PM, off at 09:00 PM, "On for 5 hours.", "~ $ save-settings" window (top edge visible at the bottom of the screen), ~/sky/ window: "The light answers the real sky of this place." automatic (where the lamp is) or a city, Status dot (green) in the page header, ~/time-zone/ window: Europe/Berlin, local time readout, "change time zone" button, ~/weekends/ window: "on, like every day" or "off on saturday and sunday" (+29 more)

### Community 8 - "Settings Record Core"
Cohesion: 0.10
Nodes (37): begin(), changeDay(), checksum(), clockTime(), digit(), ends(), firstWrong(), formatTime() (+29 more)

### Community 9 - "Wiring Card and Breadboard"
Cohesion: 0.08
Nodes (37): Wiring Card (wiring_card.html), 3V3 OUT (pin 36), not the 3V3_EN pad (pin 37), BH1750 light sensor (SDA GP2, SCL GP3), Buck converter, CommitMono font, 400 and 700 (embedded woff2), Connections tables (part / pin, Pico 2 W, physical pin), DC jack, Diode between buck +VOUT and Pico VSYS (+29 more)

### Community 10 - "Evening Schedule Spec"
Cohesion: 0.10
Nodes (38): Evening schedule: spec, Switch the projector's 12 V with a logic-level MOSFET on GP20, Always-on timer keeps the time across restarts (aon_timer_set_time), Bench tests (Kleinanzeigen YG300 on the wall, 2026-11-29), BH1750 light sensor (not used, stays wired), WiFi join failure (status 4) caused by an extra 4 s wait at boot, Build steps (spec, clock, resting, off time, switch-on, bench tests, docs, run now by hand), Schedule block in config.h (SCHEDULE_ENABLED, SCHEDULE_START, SCHEDULE_OFF, SCHEDULE_SKIP_WEEKENDS, SCHEDULE_TIMEZONE) (+30 more)

### Community 11 - "Guide Shot Builder"
Cohesion: 0.09
Nodes (25): arrows(), base(), bench_step(), box(), cage_step(), corners(), faces_away(), ins_occ() (+17 more)

### Community 12 - "Settings Page Guide"
Cohesion: 0.08
Nodes (35): Settings page, Closing (3 minutes with nobody on it, 15 minutes at most with an open page), Fresh start (power-on or first start after a flash, scratch register empty), GeoNames cities15000 (CC BY 4.0), Host tests (tests/settings_host, tests/portal_host, tests/schedule_host), Hours setting (on from, off at), The lamp cannot see the projector, The Lamp page (+27 more)

### Community 13 - "Sky Client Interface"
Cohesion: 0.05
Nodes (24): SkyClient, BUF, client_, consecFail_, downSinceMs_, due_, ipHost_, ipPath_ (+16 more)

### Community 14 - "Print Profiles and Plates"
Cohesion: 0.15
Nodes (39): Cage (3D-printed enclosure cage), Original Prusa MINI & MINI+ (180 x 180 x 180 mm), Shared print profile (0.15 mm layers, 25 % gyroid, PLA), 01 Cage floor plate (print sheet), Prusament PLA filament, PrusaSlicer 2.9.7, 02 Cage floor plate port (print sheet), 03 Cage top plate (print sheet) (+31 more)

### Community 15 - "Schedule Runtime"
Cohesion: 0.13
Nodes (30): What changes in main/, aonTime(), carryRunByHand(), clearFlag(), clockAfterBoot(), fmtLocal(), fmtWindow(), freshStart() (+22 more)

### Community 16 - "Time Zone Conversion"
Cohesion: 0.13
Nodes (35): changeDay(), changeUtc(), civilFromDays(), dayOf(), daysFromCivil(), digit(), dstAt(), hasWindow() (+27 more)

### Community 17 - "IR Profiles Model"
Cohesion: 0.10
Nodes (14): from_dict(), step(), _key_to_dict(), known_power_keys(), load_all(), name_problem(), Profile, save() (+6 more)

### Community 18 - "Projector IR Screens"
Cohesion: 0.14
Nodes (3): header(), footer_text(), Replay tally rules (restarts on a change that changes what gets sent)

### Community 19 - "Schedule State Machine"
Cohesion: 0.08
Nodes (33): Clock, clock, enabled, inside, window, decideResting(), fresh(), has() (+25 more)

### Community 20 - "IR Build Screen and Config Block"
Cohesion: 0.10
Nodes (9): BlockError, current(), find(), _hex(), _ident(), render(), write(), BuildScreen (+1 more)

### Community 21 - "IR Record Screen"
Cohesion: 0.10
Nodes (5): known_names(), Recording, Row, RecordScreen, seconds()

### Community 22 - "IR Edit Screen"
Cohesion: 0.11
Nodes (4): EditScreen, done(), done(), seconds()

### Community 23 - "Schedule Host Tests"
Cohesion: 0.11
Nodes (22): decideStart(), startStep(), testStartPaths(), Unit, byHand, fresh, hotspot, keptClock (+14 more)

### Community 24 - "Host Test Suites"
Cohesion: 0.14
Nodes (15): parseZone(), settings_host: host-side tests for main/settings_core (2806 checks), localIs(), main(), show(), testLocalTime(), testRules(), testSystemZones() (+7 more)

### Community 25 - "Sky Place Setting"
Cohesion: 0.11
Nodes (30): , K_AUTO, K_COORDS, K_NAME, Clock from NTP kept in the RP2350 always-on timer, Evening schedule (on at 16:00, off at 21:00), evening_schedule.md (schedule spec), place.* (which sky the unit shows, lookup, stored place) (+22 more)

### Community 26 - "Pico Serial Link"
Cohesion: 0.10
Nodes (12): check_pico(), pico(), close_all(), find_picos(), LearningLink, open_learning(), PicoPort, port_exists() (+4 more)

### Community 27 - "Readme Build, Flash and Wiring"
Cohesion: 0.13
Nodes (28): BOOTSEL drag-and-drop UF2 flashing (RP2350 drive), Build and flash, Raspberry Pi Pico/RP2040/RP2350 Arduino core (Earle Philhower), flash.sh (compile and flash any sketch, macOS arduino-cli), IR LED on GP21, Optional IR receiver (VS1838B) on GP22 for tests/ir_capture, IRremote library, Komorebi Bokeh Stick (ambient light installation) (+20 more)

### Community 28 - "Renderer Architecture"
Cohesion: 0.09
Nodes (25): controls.* (RotaryEncoder ISR quadrature + ClickButton grammar), Dapple stamps (additive scaled radial sprite), Encoder parameters: warmth / breeze / density / contrast, engine.* (KomorebiEngine: dapples, palette, fades, announcements), tests/eeprom_dvi_spike and tests/core1reset_flash_spike, Fresh constellation (ADC-seeded RNG re-deal), komorebi hotspot (captive portal), KY-040 rotary encoder (+17 more)

### Community 29 - "Assembly Picture Annotator"
Cohesion: 0.12
Nodes (12): Camera, crops(), dot(), font(), group_of(), main(), mark_points(), place_names() (+4 more)

### Community 30 - "Tests Readme and Flash Script"
Cohesion: 0.14
Nodes (22): tests README: DVI and WiFi setup notes, bh1750_spike: BH1750 light sensor alone on I2C1 (SDA GP2, SCL GP3), Complement and mirror modes (double-click flips the sky offsets), core1reset_flash_spike: EEPROM.commit() after stopping core1 freezes the whole board, density_spike: how many dapples before additive blowout (8 to 28), dvigfx8_test spike: paletted double-buffered canvas, chosen for the piece, eeprom_dvi_spike: EEPROM.commit() with DVI live on RP2040, video core dies, Failure signals (+14 more)

### Community 31 - "Time Zone Table Builder"
Cohesion: 0.13
Nodes (10): _change(), check(), Clock, _hours(), make_table(), offered_names(), parse_rule(), read_zone_files() (+2 more)

### Community 32 - "Flash Storage and Save"
Cohesion: 0.12
Nodes (19): begin(), commit(), get(), put(), Between page and firmware (HTTP protocol), The firmware checks everything again (400 with the wrong field's name), GET /state (what is saved and what was found, JSON), #done screen (title, text, more) (+11 more)

### Community 33 - "Annotation Sheet Drawing"
Cohesion: 0.14
Nodes (3): cells(), scene(), Sheet

### Community 34 - "Komorebi Engine"
Cohesion: 0.09
Nodes (12): KomorebiEngine, announceParam_, announceT0_, d_, disp_, fade_, lastContrast_, lastGainQ_ (+4 more)

### Community 35 - "IR Tool and Spikes Overview"
Cohesion: 0.15
Nodes (17): arduino-cli with rp2040 core, PicoDVI and IRremote (tested versions), --check command-line flag (checks without screens, exit code 0 or 1), Checks screen (can this computer do the job?), Test picture "HDMI OK" (frame and four colour bars), IR LED on GP21 (940 nm, anode on pin 27, no resistor), IR receiver on GP22 (VS1838B, VCC on 3V3 OUT), Learning program (ir_learning) on the Pico, projector_ir terminal tool (teaches the Pico a projector's remote) (+9 more)

### Community 36 - "Firmware Build and Flash"
Cohesion: 0.16
Nodes (9): build_komorebi(), build_learning(), BuildError, _compile(), _drive_roots(), _env(), find_drive(), flash() (+1 more)

### Community 37 - "IR Checks Screen"
Cohesion: 0.13
Nodes (4): main(), on_mount(), ChecksScreen, answered()

### Community 38 - "Design Principles in Assembly"
Cohesion: 0.13
Nodes (19): Blower clamp bar (Blower holder: clamp bar), Buck clamp bar (Buck converter holder: clamp bar), Buck converter, Buck tray (Buck converter holder: tray), Step 6.1: Terminal block, Step 6.2: Wagos, Step 6.3: Buck converter, Step 6: Port bay (+11 more)

### Community 39 - "Projector IR Checks"
Cohesion: 0.21
Nodes (13): blocking(), Check, check_cli(), check_core(), check_libs(), _cli_install_route(), new_checks(), _run() (+5 more)

### Community 40 - "IR Holder Renders"
Cohesion: 0.09
Nodes (22): CAD render: IR holder seen from outside the cage, Cage side wall with slotted openings, IR holder (screw-on bracket with window), Knurled rotary knob with triangle pointer, Raspberry Pi Pico board (silkscreen pins visible), Red push button, CAD render: IR holder seen from inside the cage, Brass threaded inserts beside the IR holder (+14 more)

### Community 41 - "Rotary Encoder and Arduino Fakes"
Cohesion: 0.15
Nodes (14): RotaryEncoder, pinA_, pinB_, prevAB_, QDEC, quarters_, self, taken_ (+6 more)

### Community 42 - "Fusion Scripts and Fastener Placement"
Cohesion: 0.14
Nodes (11): local_seat(), main(), placement(), CAD data and picture scripts (cad/README.md), Alan Wrench (hex key model, parked and switched off), komorebi-assembly-guide (Fusion file for the assembly pictures), Mouse veil (Fusion highlight landing in a picture), Traps (picture scripts in Fusion) (+3 more)

### Community 43 - "Portal Host Tests"
Cohesion: 0.20
Nodes (14): netsClear(), netsHas(), orEmpty(), stateJson(), Form, v, good(), hex() (+6 more)

### Community 44 - "Cage Port End Render"
Cohesion: 0.13
Nodes (17): Circuit boards mounted inside the cage, CAD render: side view of the open-lattice cage enclosure, Screw heads protruding from the top and bottom faces, Light grey panel with horizontal slots inside the cage, Threaded fitting with hex nut at the left end of the cage, Truss-patterned side wall with diagonal braces, Buck converter holder: clamp bar, Buck converter holder: tray (+9 more)

### Community 45 - "Portal Save Validation"
Cohesion: 0.18
Nodes (20): checkSave(), coordinate(), digit(), digits(), Field, len, s, hasControl() (+12 more)

### Community 46 - "Place Storage"
Cohesion: 0.21
Nodes (17): boot(), checksum(), clearRequest(), forget(), getText(), httpGet(), load(), logPlace() (+9 more)

### Community 47 - "Projector IR Tool Spec"
Cohesion: 0.17
Nodes (15): Edit screen (timeline: Power and Input groups), Edit warnings (short wait, long wait, cannot be sent), Held keys (held about 0.3 s or longer), IR noise ignored (stray signals counted, not shown as keys), Power only profile (projector finds HDMI by itself), Profiles screen (home), Unknown remotes kept as raw timings (protocol RAW), Record screen (+7 more)

### Community 48 - "Inserts and Print Files"
Cohesion: 0.12
Nodes (15): Floor plate (Cage: floor plate), Floor plate, port (Cage: floor plate, port), Heat-set insert M3, 4.0 hole (64), M3 x 6 cap head screw (6), Seam strap (Cage: seam strap, printed twice), Step 2: Floor, Step 7: Top, Top plate (Cage: top plate) (+7 more)

### Community 49 - "Sky Client Jobs"
Cohesion: 0.19
Nodes (8): NTP at every switch-on and every start of Running, SkyClient::haveTime(), SkyClient::prepareRadioForDvi(), SkyClient::serviceJob(), SkyClient::tick(), SkyClient::weatherAgeHours(), SkyClient::serviceJob(), SkyClient::tick()

### Community 50 - "Dapple State"
Cohesion: 0.11
Nodes (19): Dapple, act, ax1, ax2, ay1, ay2, bf, bp (+11 more)

### Community 51 - "Settings Page Mock Lamp"
Cohesion: 0.19
Nodes (9): handler(), do_GET(), do_POST(), gone(), json(), send(), Lamp, main() (+1 more)

### Community 52 - "Enclosure Design Language"
Cohesion: 0.21
Nodes (9): Blower bracket (Blower holder: bracket), Enclosure design language (DESIGN_LANGUAGE.md), assets/doscher: 32 private reference images, kept out of git, Jay Doscher (reference builder, doscher.com), Design language log (2026-11-23, 2026-11-25, 2026-11-29), Meshtastic enclosure (Doscher, 2024), Open questions of the design language, Raspberry Pi Recovery Kit, the first (Doscher, 2019) (+1 more)

### Community 53 - "Settings Page Build Script"
Cohesion: 0.19
Nodes (11): base36(), city_table(), header(), js_text(), main(), packed(), page(), read() (+3 more)

### Community 54 - "Settings Page Checks"
Cohesion: 0.18
Nodes (7): valid_cc(), valid_coord(), valid_pass(), valid_rule(), valid_ssid(), valid_time(), valid_zone()

### Community 55 - "IR Record and Replay Screenshots"
Cohesion: 0.16
Nodes (13): projector_ir Record screen, ready state (TUI screenshot), HDMI OK test picture, Receiver test readout before recording (NEC 0x00 0xA8), Four-step recording procedure from a cold power-on, HDMI OK test picture, Replayed key sequence: Power, Source, Up, OK, projector_ir Replay screen: confirm test picture, projector_ir README (+5 more)

### Community 56 - "Guide Shot Geometry Helpers"
Cohesion: 0.15
Nodes (11): add(), comes(), face_point(), mid(), near_edge(), neg(), part(), screws() (+3 more)

### Community 57 - "Flash Script and IR Decisions Log"
Cohesion: 0.16
Nodes (9): flash.sh script, usage(), projector_ir spec (decisions and build log), 1200 baud touch reboots the Pico into BOOTSEL, Build order (nine steps, each built and tested before the next), Building and flashing (compile, 1200 baud, wait for the drive, copy), Cold-boot rule: keys only after a real power-on, Power in setup() before WiFi, Open points (+1 more)

### Community 58 - "Encoder Parameters"
Cohesion: 0.13
Nodes (11): Param, Breeze, Contrast, Density, Warmth, Params, breeze, contrast (+3 more)

### Community 59 - "Portal Form Fields"
Cohesion: 0.12
Nodes (16): , F_CC, F_COUNT, F_KEEP_PASS, F_LAT, F_LON, F_NAME, F_OFF (+8 more)

### Community 60 - "IR Profile Data and Codes"
Cohesion: 0.23
Nodes (16): Power and input profile (Power, then the keys that pick HDMI), power_off: Power once, or twice when the projector asks to confirm, Profile JSON files (profiles/, one per projector), yg300-aliexpress profile (YG300 mini projector, AliExpress), yg300-kleinanzeigen profile (YG300 mini projector, Kleinanzeigen), Changes to main/ (protocol-generic sending and the markers), The block in config.h between the projector_ir markers, Profile data shape (keys, power, input, power_off, replay, notes) (+8 more)

### Community 62 - "Wiring Diagram"
Cohesion: 0.30
Nodes (14): Wiring diagram and connection tables, BH1750 light sensor, Buck converter, DC jack, Series diode (buck +VOUT to VSYS), Pico DVI Sock (HDMI output), Cooling fan, IR LED 5 mm 940 nm (+6 more)

### Community 63 - "Cage WAGO Holder and Boards"
Cohesion: 0.16
Nodes (14): Enclosure internal cage frame, CY CN-017-UP HDMI adapter board, White lever-nut distribution block (blue and red levers), Cage render 10: WAGO holder (CAD close-up), WAGO 221 lever connectors (x4, orange levers), WAGO holder bracket, Blower holder: clamp bar, Buck converter MP1584EN (no mounting holes) (+6 more)

### Community 64 - "Fusion Script Routines"
Cohesion: 0.23
Nodes (14): main(), apply(), setv(), walk(), find(), gather(), paint(), say() (+6 more)

### Community 65 - "Cage Working Notes"
Cohesion: 0.21
Nodes (15): Komorebi box cage: working notes (CAGE.md), 1/4-20 x 10 camera screw into the projector's tripod thread, Checks (interference, fastener copies, bed size, clearances), Fastener models (component Fasteners in komorebi-box, 130 copies), Fasteners (131 in all), Fusion traps (scripting pitfalls for the cage files), komorebi-box (Fusion assembly file, links bought parts and the cage), komorebi-cage (Fusion file, printed parts only) (+7 more)

### Community 66 - "Sky Spike Jobs"
Cohesion: 0.17
Nodes (5): SkyClient::localNow(), SkyClient::haveTime(), SkyClient::localNow(), SkyClient::prepareRadioForDvi(), SkyClient::weatherAgeHours()

### Community 67 - "Sky Client Status"
Cohesion: 0.29
Nodes (4): SkyClient::sun(), SkyClient::vector(), SkyClient::sun(), SkyClient::vector()

### Community 68 - "Projector IR Control"
Cohesion: 0.22
Nodes (7): boot(), irBegin(), offBusy(), protocolByName(), send(), switchOff(), tick()

### Community 69 - "Front Grill and Air Gaps"
Cohesion: 0.22
Nodes (9): 1/4-20 x 10 camera screw (no model), Front grill, slots (Cage: front grill, slots), Front grill, truss bays (Cage: front grill), Open: the assembly order is not tried on the real parts, Projector (YG300), Step 4: Projector, Step 8: Front grill, Cluster Deck (Doscher, 2020) (+1 more)

### Community 70 - "Label Placement Geometry"
Cohesion: 0.19
Nodes (7): beyond(), crosses(), place_label(), camera(), lattice(), place_tool(), view()

### Community 71 - "Cage Rules and Module Ports"
Cohesion: 0.15
Nodes (10): BH1750 light sensor (dome), Cage: floor plate (+X part), G-code print files and plate sheets (3d-printing, PrusaSlicer 2.9.7), Module ports (24 mm opening, four M3 on a 31.82 mm square), Review, second round (2026-11-23, PLA, brim, split parts), Cage: seam strap, Light sensor module: plate, Cage: top plate (+X part) (+2 more)

### Community 72 - "Portal Closer Timer"
Cohesion: 0.16
Nodes (10): Closer, forgottenMs_, lastSign_, lastTouch_, nobodyMs_, seen_, Why, Forgotten (+2 more)

### Community 73 - "Portal Core Types"
Cohesion: 0.15
Nodes (13): Head, Fine, NotAForm, TooLong, Join, New, None, Saved (+5 more)

### Community 74 - "Portal Save Outcomes"
Cohesion: 0.14
Nodes (14): PlaceDo, Auto, Keep, Set, SaveOut, cc, lat, lon (+6 more)

### Community 76 - "Controls Host Tests"
Cohesion: 0.18
Nodes (10): Finger, btn, clicks, holds, lastClickAt, lastHoldAt, now, pin (+2 more)

### Community 77 - "Portal State"
Cohesion: 0.15
Nodes (13): State, failed, hasPlace, lat, lon, nets, offMin, placeCc (+5 more)

### Community 78 - "Schedule Start Reasons"
Cohesion: 0.15
Nodes (13): Start, byHand, offFirst, power, run, why, Why, AllDay (+5 more)

### Community 79 - "Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 80 - "Sky-Answering Lamp Model"
Cohesion: 0.21
Nodes (13): Complement mode (default), Double press switches complement / mirror, ip-api.com (city-level location from the network), A lamp that answers the sky (sky model), Mirror mode, NTP (clock), Open-Meteo (weather, sunrise and sunset, time offset), sky.* (SkyClient: fetches, clock, keepalive, reconnects, staleness) (+5 more)

### Community 81 - "Sky Spike Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 82 - "Frame Pipeline Diagram"
Cohesion: 0.30
Nodes (12): Additive blit (stamp sprite, saturate), Once at boot (setup), 16 dapples (random params), Frame pipeline diagram (boot setup and per-frame loop), Entropy seed (16 ADC reads), Every frame loop (~60x per second), Palette + sprite (256 colors, 96px blob), Per-dapple math (position, light, shape) (+4 more)

### Community 83 - "Cage Top Render"
Cohesion: 0.24
Nodes (12): Six brass threaded inserts around a round opening, Green circuit boards inside the cage, Knurled knob protruding behind the cage, Lever-style wire connectors (blue and red levers), Enclosure cage CAD render, top view (cage-04-top), Two round openings in the right top plate, Socket head cap screws fastening the frame, Speaker partly visible at the lower edge (+4 more)

### Community 84 - "Cage Design and Assembly Order"
Cohesion: 0.29
Nodes (10): 30 mm radial blower for the projector's heat sink, Blower holder: bracket, DC plug adapter (male DC to screw terminals, AP214), Cage: end frame, port (-X end), CY HDMI plugs and ribbon (HDMI-CY-17-UP, HDMI-CY-17-DN), Open: the place of the projector's heat sink is a guess, Open points, Pico 2 W with DVI sock and HDMI plug (one rigid block) (+2 more)

### Community 85 - "Local Time Fields"
Cohesion: 0.17
Nodes (12): Local, day, dayNumber, dst, hour, minute, month, name (+4 more)

### Community 87 - "City Table Builder"
Cohesion: 0.24
Nodes (5): choose(), fold(), main(), number(), read_geonames()

### Community 88 - "Exploded Enclosure Render"
Cohesion: 0.31
Nodes (11): 3D Enclosure Render: Assembled and Exploded Views, Enclosure Bottom Plate with Board Supports, Cylindrical Button Plunger through Lid, Translucent Three-Part Device Enclosure, Enclosure Middle Shell with Side Connector Cutout, Raspberry Pi Pico W Style Board, Tactile Push Button, Rotary Encoder Module (+3 more)

### Community 89 - "Enclosure Rules and Workflow"
Cohesion: 0.33
Nodes (10): Heat-set insert M2.5, 4.0 hole (4), Our rules (structure, the look, printed parts, fasteners, in Fusion), Start values: untested wall thickness, clearance and insert hole sizes, cad/assembly_steps.json (step of every part and fastener row), Thirteen cage pictures (cage-01 to cage-13 screenshots), cad/fasteners.json (131 fasteners, one row each), Follow in this order: workflow for changing the cage, cad/guide_model.json (every occurrence of komorebi-box, 737 rows) (+2 more)

### Community 90 - "Buck Converter Fitted"
Cohesion: 0.25
Nodes (11): Black circuit board by the back wall with knurled knob outside, Buck converter module (4R7 inductor, trim pot), Screwed-down buck converter cradle, Blue and red lever distribution block, Enclosure corner with printed floor and side walls, Green controller boards with white connectors, Brass threaded inserts, Lever-nut wire connectors (orange levers) (+3 more)

### Community 91 - "Click Button Events"
Cohesion: 0.20
Nodes (10): ClickButton, Event, CLICK, HOLD, NONE, holdMs_, pin_, pressedAt_ (+2 more)

### Community 92 - "Portal Output Writer"
Cohesion: 0.31
Nodes (5): Out, cap, full, n, p

### Community 93 - "Graphify Project Rules"
Cohesion: 0.31
Nodes (9): graphify skill (.claude/skills/graphify/SKILL.md), /graphify trigger, graphify-out/graph.json knowledge graph, graphify-out/GRAPH_REPORT.md, graphify structural lookups (def, callers, callees, chain, importers, tests, outline), graphify query / path / explain / section, graphify project rules, graphify update . (after modifying code) (+1 more)

### Community 94 - "Mood Button Diagram"
Cohesion: 0.38
Nodes (7): 16 dapples (anchors, sizes, speeds, phases), Debounce (50 ms, edge only), Surprise Me button flow diagram, Engine and palette (unchanged), Entropy re-seed from 16 stirred ADC reads, New deal (fade out, reseed, fade in), Surprise me button (GP6, pin 9 to GND)

### Community 95 - "Cage Frames and Supports Notes"
Cohesion: 0.33
Nodes (8): End frame (Cage: end frame), IR inner block (IR holder: inner block, with the LED), IR outer cap (IR holder: outer cap, with the receiver), Rear frame (Cage: rear frame), Rear frame, port (Cage: rear frame, port), Step 1.2: Controls and IR holder, Step 3: Frames onto the floor, Eight G-code files have supports on

### Community 96 - "Assembly Hero Render"
Cohesion: 0.27
Nodes (10): Enclosure assembly hero render (isometric CAD view), Assembled open-frame device enclosure, Internal electronics boards with button-like controls, Side-mounted round speaker driver, Socket head cap screw fasteners, Brass threaded inserts around the top openings, Top plate with cutouts, two round openings and threaded inserts, Triangulated truss side panel (+2 more)

### Community 97 - "Controls Exploded View"
Cohesion: 0.38
Nodes (10): Red push button with panel nut (callout 2), DC power socket (callout 3), S1 controls exploded assembly diagram, Rotary encoder with knurled knob (callout 1), Hex key driving the M3 screws, IR block (callout 4), IR cap (callout 5), 2x M3x12 socket head screws (callout 6) (+2 more)

### Community 98 - "Frames Exploded View"
Cohesion: 0.42
Nodes (10): Two-piece base plate with threaded inserts, Green circuit board visible through rear frame slot, S3 frames exploded assembly view, End frame with truss cutouts (callout 2), Hex key driving screws from underneath, 8x M3x8 socket head screws (callout 3), Rear frames (callout 1), Red push button on rear frame (+2 more)

### Community 99 - "Terminal Block Exploded View"
Cohesion: 0.31
Nodes (10): Assembly Step 6: Terminal Block Exploded View, DC Barrel Jack on Rear Panel, Mounted Circuit Boards, GDSTIME Brushless DC Fan (24V 0.06A), Enclosure Frame with Brass Threaded Inserts, Hex Key (Allen Wrench), 1x M3x8 Socket Head Screw, Panel-Mount Button on Rear Panel (+2 more)

### Community 101 - "Render and Projector Headers"
Cohesion: 0.22
Nodes (4): GET / (the page, gzipped, from flash), SunPos, azimuth_deg, elevation_deg

### Community 102 - "Portal Network List"
Cohesion: 0.22
Nodes (10): Net, open, rssi, ssid, Nets, at, keep, n (+2 more)

### Community 103 - "Checks Screen Screenshot"
Cohesion: 0.29
Nodes (9): Arduino command line (arduino-cli) 1.6.0, IR library (IRremote) 4.7.1, Program on the Pico: learning program, version 3, Connected Pico 2W on cu.usbmodem1131101, PicoDVI library 1.3.2, Port free check, Profiles screen (next step), Pico board support (rp2040) 6.4.0 (+1 more)

### Community 104 - "Blower Exploded View"
Cohesion: 0.42
Nodes (9): Blower Mounting Exploded Assembly Diagram (s1), GDSTIME Brushless DC Blower, 24V (step 3), Blower Bracket (step 1), 2x M3x8 Bracket Screws (step 2), Blower Clamp Bar (step 4), 1x M3x8 Clamp Screw (step 5), Hex Key, Port End Frame (+1 more)

### Community 105 - "Frames Fitted Render"
Cohesion: 0.39
Nodes (9): Split bottom plates with cutouts, cap screws and brass inserts, Two-section rectangular enclosure with slotted front panels, Green circuit board behind front slot (appears to be a Pi Pico), Red momentary push button, Assembly render s3-frames-after: enclosure seen from below, Knurled rotary knob with pointer mark, Round panel socket (possibly DC barrel jack), Small screwed bracket with rectangular opening above knob (+1 more)

### Community 106 - "Buck Cradle Before Render"
Cohesion: 0.33
Nodes (9): Empty buck converter cradle with ribs and screwed-down base, Circled brass heat-set insert on buck mount boss, Green PCBs with white connectors and USB/HDMI-type adapter, Panel-mounted DC barrel jack with solder lugs, Brass heat-set threaded inserts in enclosure frame, Lever wire connectors with blue and red levers, Rear-wall panel-mounted cylindrical component with two blade terminals, Black PCB with pin header on rear wall (+1 more)

### Community 107 - "Wago Exploded View"
Cohesion: 0.39
Nodes (9): 2x M3x8 bracket screws, 1x M3x8 clamp bar screw, GDSTIME 24V 0.06A brushless DC fan, Assembly step S6: Wago exploded view, Enclosure frame with brass threaded inserts, Hex key (Allen wrench), Wago bracket, Wago clamp bar (+1 more)

### Community 108 - "Top Plates Exploded View"
Cohesion: 0.31
Nodes (9): Assembly Step 7: Top Plates Exploded View, Enclosure Truss Frame, Hex Key, 2x M3x8 Screws (seam strap), 13x M3x8 Socket Head Screws (top plates), Mini Projector (inside enclosure), Seam Strap, Brass Threaded Inserts (+1 more)

### Community 109 - "Cage Underside Render"
Cohesion: 0.33
Nodes (7): Chamfered port and access openings in underside, Screwed-on bottom plate with access cutouts, White dome on screwed bracket (possibly sensor lens or diffuser), Cutout exposing green PCB pin header, CAD render: enclosure cage seen from underside, Round speaker on yellow panel at cage side, Central cross-shaped threaded mount boss

### Community 110 - "Schedule Start State Fields"
Cohesion: 0.22
Nodes (9): StartIn, clock, enabled, hand, inside, owed, startFlag, was (+1 more)

### Community 111 - "Profiles Screen Screenshot"
Cohesion: 0.33
Nodes (9): Build komorebi with the profile and flash it (key b), Learning program flashed onto the Pico for Record and Replay (key l), Timed NEC IR sequence: Power 3.0 s, Source 11.0 s, Up 12.5 s, OK 14.0 s after power-on, Power-only profile for a projector that finds HDMI by itself (key o), New profile by recording the remote (key n), Replay the selected profile (key enter), projector_ir Profiles screen (terminal UI), Profile yg300-aliexpress (Power and input) (+1 more)

### Community 113 - "Fritzing Breadboard Diagram"
Cohesion: 0.46
Nodes (8): Fritzing breadboard wiring diagram (wiring_bb), Button wiring: GP5 (pin 7) and physical pin 9 (GP6), DVI wiring: GP12-GP19 plus GND to DVI Sock (D0, CK, D2, D1 pairs), DVI Sock HDMI breakout, Encoder wiring: SW to GP3, DT to GP4, + to 3V3 (pin 36), GND to pin 38, CLK to physical pin 8, Raspberry Pi Pico 2 W, Tactile push button, Rotary encoder module (CLK, DT, SW, +, GND)

### Community 114 - "Floor Exploded View"
Cohesion: 0.50
Nodes (8): Exploded assembly view: floor plate with seam strap and buck tray (s2), Buck tray (step 3), Two-part floor plate with seam, cutouts and threaded inserts, Hex key (Allen wrench), 2x M3x6 socket head screws (step 4), 2x M3x8 socket head screws (step 2), Seam strap (step 1), Brass threaded inserts in floor plate

### Community 115 - "Projector Fitted Render"
Cohesion: 0.43
Nodes (8): Circuit board with pin headers behind the projector, Panel-mount DC barrel socket, DC plug with green screw-terminal adapter at the projector's rear, Open 3D-printed enclosure frame (base with cutouts, side rails), Small HDMI adapter board with ribbon connector on projector rear, Mini projector (white and yellow body, front lens, top buttons), Assembly step 4 render: projector seated in the open enclosure (after), Brass threaded inserts in the top rails

### Community 116 - "Projector Bay Before Render"
Cohesion: 0.29
Nodes (8): Assembly render s4: enclosure before projector install, Black PCB module on side wall, Green carrier PCB with white plug connectors, Small green board with side connector and ribbon-socket adapter, Split printed enclosure frame with threaded inserts, Floor plate mounts, holders and cutouts, Panel-mounted round button or switch, Panel-mounted jack socket

### Community 117 - "Terminal Splitter Render"
Cohesion: 0.32
Nodes (8): Assembly render s6: terminal splitter installed (after), GDSTime 24V 0.06A brushless DC fan, Panel-mount DC power jack on rear wall, 3D-printed enclosure base and frame, Brass threaded inserts and socket head screws, Lever-clamp wire splitter terminal (blue/red levers), Panel-mount button or switch on rear wall, Small PCB module with lens and pin header on rear wall

### Community 118 - "Terminal Bay Before Render"
Cohesion: 0.39
Nodes (8): Panel-mounted DC power jack with solder lugs, Upright circuit board with pin header beside the rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure frame with trussed side wall and vented floor, White-circled threaded insert on the side ledge (step 6 terminal fixing point), Assembly step 6 render: enclosure corner before terminal is fitted, Panel-mounted round component with two terminals (button or switch), Brass threaded inserts in frame bosses

### Community 119 - "Wago Fitted Render"
Cohesion: 0.36
Nodes (8): Small black circuit board mounted on rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure base with mounts and cutouts, Stacked orange-lever wire connectors on side wall, Rear panel jack and round fitting with solder lugs, Assembly step render: Wago splitter block placed in enclosure corner, Brass threaded heat-set inserts, Grey inline Wago-style splitter block with blue and red levers

### Community 120 - "Top Fitted Render"
Cohesion: 0.25
Nodes (8): Assembly Step 7 Render: Top Fitted (after), Small Board with Gold Connector at Projector Port, Green Circuit Board with Pin Header (under top openings), White Mini Projector with Button Panel, Black Socket Head Screws (top perimeter), Side-Facing Speaker in Yellow Block, Brass Threaded Inserts in Top Face, Skeletal Top Frame Plates

### Community 121 - "Front Grill Exploded View"
Cohesion: 0.29
Nodes (8): Assembly Step 8: Front Grill (exploded view), Front Grill, Hex Key, 8x M3x8 Socket Head Screws, Speaker in Yellow Housing, Brass Threaded Inserts, Truss Enclosure Frame, Lever Wire Connectors

### Community 122 - "Cage Blower Render"
Cohesion: 0.39
Nodes (8): Centrifugal blower fan on cage standoffs, Small regulator board with 4R7 inductor and trim pot, Open-frame internal cage with socket head screws, Panel-mount DC barrel jack with solder lugs, DC barrel plug with ribbed strain relief, Right-angle HDMI adapter board (CN-017-UP, CY), CAD render: blower mounted in the enclosure cage, Lever wire connector block (blue and red levers)

### Community 123 - "Place Info Record"
Cohesion: 0.25
Nodes (7): Info, cc, lat, lon, name, SkyClient, stored()

### Community 124 - "Edit Screen Screenshot"
Cohesion: 0.32
Nodes (7): Escape Discards Changes, Input Keys: Source, Up, OK (NEC 0x00 0x97/0x95/0x9E), Key Table (code, wait, after power-on, note), Power Key (NEC 0x00 0xA8, toggle), Continue to Replay (enter), projector_ir Edit Screen (TUI screenshot), Send Key Now (x)

### Community 125 - "Replay Ready Screenshot"
Cohesion: 0.25
Nodes (6): HDMI OK test picture visual check, Pico as timed IR key sender, projector_ir Replay screen (ready state screenshot), Continue to Save step, Send selected key alone (x), Timed IR key sequence (Power 2.6 s, Source 10.4 s, Up 12.1 s, OK 13.9 s)

### Community 128 - "Blower and Port End Frame Steps"
Cohesion: 0.48
Nodes (7): Blower (bought part, helps the heat sink), DC plug adapter and HDMI plug of the projector, End frame, port (Cage: end frame, port), Step 1.3: Blower on the port end frame, Step 1: On the bench, Step 5: Port end frame, Port bay: 34 mm cavity for plugs and wires

### Community 129 - "Bench Assembly Steps"
Cohesion: 0.33
Nodes (7): Controls: encoder with knob, button, DC socket (held by their own nuts), M2.5 x 5 cap head screw (4, for the Pico), M3 x 8 cap head screw (48), Pico with DVI sock and hat, Pico holder (Pico holder: base), Step 1.1: Pico and rear frame, Tools: hex keys 2.5 mm and 2 mm, camera screw tool, spanner or pliers, soldering iron with insert tips

### Community 130 - "Rear Assembly Render"
Cohesion: 0.57
Nodes (7): Rear assembly render (3D view of inner side with labelled parts and ringed fastener positions), Dashed-ringed hole positions, mainly along the lower rail, IR block (block on the upper rail beside the port openings), Pico holder, Port rear frame (left section with round port openings), Rear frame (right section with ventilation-style slots), Solid-ringed brass inserts on upper rail, IR block and Pico holder

### Community 131 - "Controls Fitted Render"
Cohesion: 0.29
Nodes (7): S1 Controls Assembly Render (After), Control panel plate with slotted openings, Black knurled rotary knob, Red push button with hex nut, Round panel-mounted socket, Socket head screws in side bosses, Brass threaded inserts in top ledge

### Community 132 - "Pico Exploded View"
Cohesion: 0.48
Nodes (7): S1 Pico Exploded Assembly View, 4x M2.5x5 Screws (callout 3), 2x M3x8 Screws (callout 5), Pico board (callout 2), Pico Holder (callout 1), Rear Frame (callout 4), Brass Threaded Inserts in Rear Frame

### Community 133 - "Projector Exploded View"
Cohesion: 0.52
Nodes (7): Camera Screw (step 4 item 4), DC Barrel Plug with Screw Terminals (step 4 item 3), Assembly Step 4: Projector Exploded View, Printed Enclosure Frame, HDMI Plug Adapter Board (step 4 item 2), Panel-Mount DC Jack, Mini Projector (step 4 item 1)

### Community 134 - "Port End Before Render"
Cohesion: 0.33
Nodes (7): Enclosure base plates with cutouts, screw holes and round feet, Three circled holes along the plate edge at the port end, Mini projector (port end with USB, card slot, DC jack and vents), End panel with panel-mount jack and circuit boards, Assembly render s5: port end, before (underside view), Ribbon connector adapter plugged into the projector, Green screw terminal adapter at the projector port end

### Community 135 - "Buck Converter Exploded View"
Cohesion: 0.52
Nodes (7): Buck converter board (callout 1), Printed buck converter cradle in enclosure, Clamp bar (callout 2), Socket head clamp screw, Assembly step 6: buck converter exploded view, Brass heat-set threaded insert, Hex key (Allen wrench)

### Community 136 - "Wago Before Render"
Cohesion: 0.38
Nodes (7): White circle callouts around the splitter, GDSTIME 24V 0.06A brushless DC fan, 3D-printed enclosure chassis with fan and connector seats, Rear-panel jack and button with solder terminals, Assembly render s6: WAGO splitter, before view, Brass threaded inserts in enclosure frame, WAGO-style lever splitter connector (2 in, 4 out, blue/red levers)

### Community 137 - "Underside Modules Exploded View"
Cohesion: 0.43
Nodes (7): Assembly Step 9: Underside Modules Exploded View, Light Sensor Module, Sensor Plate, 2x M3x12 and 2x M3x8 Screws, Brass Threaded Inserts in Enclosure Underside, Tripod Adapter, 4x M3x6 Screws

### Community 138 - "Cage Bay Render"
Cohesion: 0.43
Nodes (7): CAD render: cage bay without top plate, Cage enclosure with slotted side walls, Electronics and connectors beside projector, GDSTIME brushless DC fan, Knurled rotary knob on side wall, Mini projector in bay (white and yellow body, button row), Red push button on side wall

### Community 139 - "Cage Front Grill Render"
Cohesion: 0.43
Nodes (7): Enclosure cage CAD render: front grill view, Lever-style wire connectors, Dual-row pin header on internal board, Screw-fastened flat panel assembly, Speaker driver in yellow housing, Top plate with circular openings and truss cutouts, Open truss-panel enclosure cage

### Community 140 - "Place Record Fields"
Cohesion: 0.29
Nodes (7): Rec, cc, check, lat, lon, magic, name

### Community 141 - "WiFi Credentials Record"
Cohesion: 0.33
Nodes (7): checksum(), WifiRec, check, magic, pass, ssid, wifiRecRead()

### Community 142 - "Zone Change Record"
Cohesion: 0.29
Nodes (7): Change, at, day, kind, month, wday, week

### Community 143 - "Sky Core Sun Position"
Cohesion: 0.33
Nodes (3): SunPos, azimuth_deg, elevation_deg

### Community 144 - "Sky Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 145 - "IR Build Screenshot"
Cohesion: 0.38
Nodes (5): projector_ir Build and flash screen, build in progress (screenshot), arduino-cli compile for rp2040:rp2040:rpipico2w, Build and flash komorebi with a projector profile, projector_ir block in main/config.h, yg300-kleinanzeigen profile (YG300 mini projector)

### Community 146 - "Host Test Runners"
Cohesion: 0.29
Nodes (5): schedule_host: host-side tests for main/schedule_core and the button (5302 checks), sky_host: host-side tests for main/sky_core (54 checks), run.sh script, open_meteo_404.html fixture (Open-Meteo "Not Found" error body), run.sh script

### Community 147 - "Sky Spike Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 148 - "Modules Assembly Step"
Cohesion: 0.53
Nodes (5): Light sensor (dome out, in a module port), M3 x 12 cap head screw (4, through a module and a plate), Sensor module plate (Light sensor module: plate), Step 9: Modules, Tripod adapter (Bottom Adapter for Magic Arm Nut)

### Community 149 - "Floor Before Render"
Cohesion: 0.47
Nodes (6): Dashed-ringed positions on the smaller floor piece, Floor plate cutouts (octagonal openings, round holes, slots), Enclosure floor plate CAD render with ringed hole positions (before), Solid-ringed insert positions flanking the seam, Brass threaded inserts in floor plate, Two-piece floor plate split by a seam

### Community 150 - "Port End Fitted Render"
Cohesion: 0.40
Nodes (6): CAD render: assembled enclosure seen from below and one side, Base plates with cutouts, screw heads and brass insert holes, Electronics bay with brackets and a green circuit board, Threaded panel-mount connector with hex nut at the end wall, Mini projector body with port face, vents and speaker, Side wall with diagonal truss-style openings

### Community 151 - "Port End Exploded View"
Cohesion: 0.47
Nodes (6): Assembly Step 5: Port End Frame Exploded View, Enclosure Base Plate, Hex Key (Allen Wrench), 3x M3x8 Socket Head Screws, Port End Frame, Projector Unit

### Community 152 - "Top Before Render"
Cohesion: 0.40
Nodes (6): Assembly step 7 render: open top with threaded inserts circled (s7-top-before.png), Upright circuit boards beside the projector, Dark enclosure frame with lattice-braced end wall, Small HDMI adapter boards with flat-cable connectors, Yellow and white mini projector inside the enclosure, Brass threaded inserts in the top rim (13 circled)

### Community 153 - "Grill Fitted Render"
Cohesion: 0.40
Nodes (6): Assembly render s8: enclosure after grill panel fitted, Yellow-faced module with large round aperture (speaker or lens), Slotted grill side panel (rows of chamfered vent slots), Socket head screws joining the panels, Top plate with two large round openings and threaded inserts, Truss-pattern open frame walls and top

### Community 154 - "Underside Modules Fitted Render"
Cohesion: 0.47
Nodes (6): Underside base plate with openings, White hemispherical dome module (likely motion sensor lens), Assembly step 9 render: underside with modules fitted (after), Socket head screws fastening plates and modules, Speaker in yellow side panel, Four-lug mount boss with central threaded hole

### Community 155 - "Cage Front-Right Render"
Cohesion: 0.33
Nodes (6): CAD render: enclosure cage, front-right view, Green circuit board at right end of cage, Panels joined with socket head screws, Yellow box with round speaker driver, Top plate with round openings and small mounting holes, Open truss-pattern cage frame

### Community 156 - "Cage Rear-Left Render"
Cohesion: 0.33
Nodes (5): Internal Electronics (boards and yellow and white components), Knurled Rotary Knob, Red Push Button, Cage Enclosure CAD Render (rear-left view), Round Panel Socket (likely power jack)

### Community 157 - "Top Plate Part Render"
Cohesion: 0.33
Nodes (6): Top plate: large chamfered rectangular window, Top plate: two cutouts split by a diagonal rib, Top plate: two chamfered slots along one edge, Top plate: two large round openings, each with small holes around it, Top plate: small through-holes around perimeter, Top Plate (p03) isometric CAD render

### Community 158 - "Fade States"
Cohesion: 0.33
Nodes (6): FadeState, Dark, Idle, In, Out, SighOut

### Community 159 - "Location Fields"
Cohesion: 0.33
Nodes (6): Location, city, lat, lon, utc_offset_s, valid

### Community 160 - "Offset Range Fields"
Cohesion: 0.33
Nodes (6): OffsetRanges, breeze, contrast, density, exposure, warmth

### Community 161 - "Offset Fields"
Cohesion: 0.33
Nodes (6): Offsets, breeze, contrast, density, exposure, warmth

### Community 162 - "Build Done Screenshot"
Cohesion: 0.40
Nodes (5): arduino-cli compile for rp2040:rp2040:rpipico2w, builds/komorebi_yg300-kleinanzeigen.uf2, projector_ir block in main/config.h, Profile yg300-kleinanzeigen (YG300 mini projector), projector_ir TUI: Build and flash screen (build done)

### Community 163 - "Record Screen Screenshot"
Cohesion: 0.33
Nodes (5): Edit Screen (next step after recording), "HDMI OK" Test Picture, NEC IR Codes (Power 0xA8, Source 0x97, Up 0x95, OK 0x9E), Profiles Screen, projector_ir Record Screen (TUI screenshot)

### Community 164 - "Settings Page Look and Build Rules"
Cohesion: 0.47
Nodes (4): CAN design language (windows titled like file paths, mono type, lowercase labels, one accent colour), The CAN look tested (36412 bytes gzipped, mock.py, Pixel over the real hotspot, fresh reviewer), Change the page (build, then flash), Page size limit: 60000 bytes gzipped

### Community 165 - "Sky Spike Location Type"
Cohesion: 0.33
Nodes (6): Location, city, lat, lon, utc_offset_s, valid

### Community 166 - "Sky Spike Offset Ranges"
Cohesion: 0.33
Nodes (6): OffsetRanges, breeze, contrast, density, exposure, warmth

### Community 167 - "Sky Spike Offsets Type"
Cohesion: 0.33
Nodes (6): Offsets, breeze, contrast, density, exposure, warmth

### Community 168 - "Printed Holders Figure"
Cohesion: 0.60
Nodes (5): Blower bracket, Buck tray, Assembly figure: printed holders (blower bracket, Wago bracket, buck tray), Brass threaded insert (circled on each holder), Wago bracket

### Community 169 - "Blower Fitted Render"
Cohesion: 0.60
Nodes (5): Assembly render: S1 blower after installation, GDSTIME 24V brushless DC blower fan, Blower mount: cradle and screwed tabs, Brass threaded inserts in frame flanges, 3D-printed truss frame panel

### Community 170 - "Pico Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render: step 1, Pico mounted (after), Raspberry Pi Pico board (mounted), Screw heads on plate face, Slotted enclosure plate with rectangular openings, Brass threaded inserts (three in side ledge)

### Community 171 - "Pico Before Render"
Cohesion: 0.50
Nodes (4): Assembly Step Render: Slotted Enclosure Plate with Marked Positions, Protruding Posts on Inner Face, Slotted Enclosure Plate, Brass Threaded Inserts (three visible on top ledge)

### Community 172 - "Floor Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render s2: enclosure floor after step (seen from underneath), Floor cutouts (octagonal openings, round holes, slots), Small strap bridging the floor seam, held by two socket-head screws, Brass threaded inserts fitted in the floor, Two-piece floor plate with centre seam

### Community 173 - "Frames Before Render"
Cohesion: 0.40
Nodes (5): Assembly render: underside of two-part plate with eight holes circled, Eight circled holes along the plate edges, Small bridge piece screwed across the plate seam with two socket screws, Brass threaded inserts in the plate underside, Two-part flat plate with cutouts and a seam (seen from below)

### Community 174 - "Grill Before Render"
Cohesion: 0.50
Nodes (5): Assembly step 8 render: enclosure before the grill is fitted, Open truss enclosure frame with screwed panels, Front fixing points (four top, four bottom, circled), Lever wire connectors (blue and red levers), Mini projector (grey and yellow, front lens)

### Community 175 - "Modules Before Render"
Cohesion: 0.50
Nodes (5): Screwed base panels with cutouts, Module mounting points (eight circled holes), Step 9 render: underside before modules are fitted, Speaker in enclosure side, Brass threaded inserts

### Community 176 - "Cage Buck Tray Render"
Cohesion: 0.60
Nodes (5): Cage render 07: buck converter tray (CAD view), Buck tray with corner brackets locating the board edges, Brass threaded inserts in the cage, Buck converter module (4R7 inductor, trimpot, 8-pin regulator IC), Socket head cap screws holding the tray tabs

### Community 177 - "Cage Front Grill Slots Render"
Cohesion: 0.40
Nodes (5): Cage CAD render 11: front grill slots, Open cage enclosure frame with truss cutouts, Front-facing speaker in yellow housing, Screwed top plate with cutouts, Slotted front grill panel

### Community 178 - "Blower Bracket Part Render"
Cohesion: 0.40
Nodes (5): P16 Blower Bracket (CAD render), Raised corner boss with hole, Open forked cradle frame, Lipped side wall, Two-hole screw-down foot with gusseted stem

### Community 179 - "Place Source Kinds"
Cohesion: 0.40
Nodes (5): Source, Config, Network, Unit, Unknown

### Community 181 - "Sky Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 182 - "IR Save Screenshot"
Cohesion: 0.60
Nodes (5): Power and Input IR Keys, Profile Name Field (lower case and hyphens, names the built file), Shareable Projector Profile (projector_ir/profiles/), Replay Run Verification, projector_ir Save Screen (terminal UI screenshot)

### Community 183 - "Portal Old Credentials Test"
Cohesion: 0.40
Nodes (5): OldCreds, check, magic, pass, ssid

### Community 184 - "Sky Spike Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 185 - "End Frames Figure"
Cohesion: 0.83
Nodes (4): End frame (trussed, flanged top and bottom), Assembly render: the two I-shaped end frames, Ringed hole positions (solid and dotted markers), Port end frame (trussed, with extra holes along lower flange)

### Community 186 - "Floor Plates Figure"
Cohesion: 0.83
Nodes (4): Assembly Figure I: Floor Plates (isometric render), Floor plate, Ring markers on holes (solid and dashed), Port floor plate

### Community 187 - "Top Plates Figure"
Cohesion: 1.00
Nodes (4): Assembly render: top plates with highlighted holes, Twelve highlighted holes across the top plates, Port top plate, Top plate

### Community 188 - "Blower Before Render"
Cohesion: 0.67
Nodes (4): Assembly render: s1 blower, before (truss frame with two insert positions circled), Highlighted blower mounting inserts (two, lower flange), Brass threaded inserts in frame flanges, Truss frame part with upper and lower flanges

### Community 189 - "Controls Before Render"
Cohesion: 0.50
Nodes (4): Control panel plate with chamfered slots and round holes, Assembly render: s1 controls, before (bare control panel), White circle markers at both ends of the upper-left slot, Brass threaded inserts in the panel's rear flange

### Community 190 - "Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor Plate Through Cutouts (two large round, chamfered windows, long slot, short rounded slot), P01 Floor Plate (enclosure part render), Floor Plate Raised Upright Tab, Floor Plate Small Round Holes

### Community 191 - "Port Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor plate chamfered cutouts (three small, one large), P02 Floor Plate (port) CAD render, Floor plate round through-holes along edges, Floor plate upright ribs (two raised tabs)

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

### Community 197 - "Front Grill Slots Part"
Cohesion: 0.67
Nodes (3): P11 Front Grill with Slots (CAD render), Rear flange with four round holes, Grill slot array (4 columns x 5 rows of chamfer-ended slots)

### Community 198 - "Pico Holder Part"
Cohesion: 0.67
Nodes (3): Central chamfered cutout window, Cylindrical mounting bosses with holes, P12 Pico Holder (3D part render)

## Ambiguous Edges - Review These
- `Side-mounted round speaker driver` → `Yellow block behind the speaker (possibly speaker housing or battery)`  [AMBIGUOUS]
  enclosure/assets/assembly/hero.png · relation: conceptually_related_to
- `DC Barrel Jack on Rear Panel` → `Lever Terminal Block (blue and red levers)`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-terminal-exploded.png · relation: shares_data_with
- `01 Cage floor plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `03 Cage top plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `Green circuit board behind front slot (appears to be a Pi Pico)` → `Round panel socket (possibly DC barrel jack)`  [AMBIGUOUS]
  enclosure/assets/assembly/s3-frames-after.png · relation: conceptually_related_to
- `Rear panel jack and round fitting with solder lugs` → `Grey inline Wago-style splitter block with blue and red levers`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-wago-after.png · relation: shares_data_with
- `Small regulator board with 4R7 inductor and trim pot` → `Lever wire connector block (blue and red levers)`  [AMBIGUOUS]
  enclosure/assets/cage-09-blower.png · relation: conceptually_related_to
- `Small regulator board with 4R7 inductor and trim pot` → `Panel-mount DC barrel jack with solder lugs`  [AMBIGUOUS]
  enclosure/assets/cage-09-blower.png · relation: shares_data_with
- `DC Barrel Plug with Screw Terminals (step 4 item 3)` → `Panel-Mount DC Jack`  [AMBIGUOUS]
  enclosure/assets/assembly/s4-projector-exploded.png · relation: conceptually_related_to
- `White circle callouts around the splitter` → `Brass threaded inserts in enclosure frame`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-wago-before.png · relation: references
- `Dashed-ringed positions on the smaller floor piece` → `Solid-ringed insert positions flanking the seam`  [AMBIGUOUS]
  enclosure/assets/assembly/s2-floor-before.png · relation: conceptually_related_to
- `Raspberry Pi Pico board (mounted)` → `Screw heads on plate face`  [AMBIGUOUS]
  enclosure/assets/assembly/s1-pico-after.png · relation: conceptually_related_to
- `Quick Kit 2024 editions, incl. Quick Kit Mini (Doscher, 2023)` → `Principle 7: Air gaps (nothing sits in front of a vent)`  [AMBIGUOUS]
  enclosure/DESIGN_LANGUAGE.md · relation: cites
- `Clear domed LED (likely IR emitter)` → `Small board with resistors R1, R2, R3`  [AMBIGUOUS]
  enclosure/assets/cage-13-ir-holder-inside.png · relation: shares_data_with
- `Speaker partly visible at the lower edge` → `Enclosure cage CAD render, top view (cage-04-top)`  [AMBIGUOUS]
  enclosure/assets/cage-04-top.png · relation: references

## Knowledge Gaps
- **642 isolated node(s):** `BUF`, `client_`, `consecFail_`, `downSinceMs_`, `due_` (+637 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 941 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **14 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Building the cage (ASSEMBLY.md build guide)` connect `Cage Assembly Steps and Parts` to `Blower and Port End Frame Steps`, `Bench Assembly Steps`, `Rear Assembly Render`, `Controls Fitted Render`, `Pico Exploded View`, `Projector Exploded View`, `Port End Before Render`, `Buck Converter Exploded View`, `Wago Before Render`, `Underside Modules Exploded View`, `Print Profiles and Plates`, `Modules Assembly Step`, `Floor Before Render`, `Port End Fitted Render`, `Port End Exploded View`, `Top Before Render`, `Grill Fitted Render`, `Underside Modules Fitted Render`, `Top Plate Part Render`, `Design Principles in Assembly`, `Printed Holders Figure`, `Blower Fitted Render`, `Pico Fitted Render`, `Pico Before Render`, `Floor Fitted Render`, `Frames Before Render`, `Grill Before Render`, `Modules Before Render`, `Inserts and Print Files`, `Fusion Scripts and Fastener Placement`, `Blower Bracket Part Render`, `Cage Port End Render`, `End Frames Figure`, `Floor Plates Figure`, `Top Plates Figure`, `Blower Before Render`, `Controls Before Render`, `Floor Plate Part Render`, `Port Floor Plate Part Render`, `Port Rear Frame Part Render`, `Light Sensor Plate Part Render`, `Cage Working Notes`, `Front Grill and Air Gaps`, `Front Grill Slots Part`, `Pico Holder Part`, `Cage Design and Assembly Order`, `Enclosure Rules and Workflow`, `Buck Converter Fitted`, `Cage Frames and Supports Notes`, `Assembly Hero Render`, `Controls Exploded View`, `Frames Exploded View`, `Terminal Block Exploded View`, `Blower Exploded View`, `Frames Fitted Render`, `Buck Cradle Before Render`, `Wago Exploded View`, `Top Plates Exploded View`, `Floor Exploded View`, `Projector Fitted Render`, `Projector Bay Before Render`, `Terminal Splitter Render`, `Terminal Bay Before Render`, `Wago Fitted Render`, `Top Fitted Render`, `Front Grill Exploded View`?**
  _High betweenness centrality (0.196) - this node is a cross-community bridge._
- **What connects `BUF`, `client_`, `consecFail_` to the rest of the system?**
  _642 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Settings Page Script` be split into smaller, more focused modules?**
  _Cohesion score 0.08413461538461539 - nodes in this community are weakly interconnected._
- **Why does `Enclosure README (index of the printed open cage)` connect `Print Profiles and Plates` to `Cage Working Notes`, `Bench Assembly Steps`, `Cage Assembly Steps and Parts`, `Cage CAD Builder`, `Front Grill and Air Gaps`, `Cage Rules and Module Ports`, `Fusion Scripts and Fastener Placement`, `Guide Shot Builder`, `Inserts and Print Files`, `Enclosure Design Language`, `Enclosure Rules and Workflow`, `Assembly Picture Annotator`?**
  _High betweenness centrality (0.153) - this node is a cross-community bridge._
- **Should `Cage Assembly Steps and Parts` be split into smaller, more focused modules?**
  _Cohesion score 0.03773584905660377 - nodes in this community are weakly interconnected._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Side-mounted round speaker driver` and `Yellow block behind the speaker (possibly speaker housing or battery)`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **What is the exact relationship between `DC Barrel Jack on Rear Panel` and `Lever Terminal Block (blue and red levers)`?**
  _Edge tagged AMBIGUOUS (relation: shares_data_with) - confidence is low._