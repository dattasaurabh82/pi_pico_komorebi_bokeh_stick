# Graph Report - pi_pico_komorebi  (2026-12-22)

## Corpus Check
- 17 files · ~179,127 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 2985 nodes · 5820 edges · 208 communities (188 shown, 20 thin omitted)
- Extraction: 87% EXTRACTED · 13% INFERRED · 0% AMBIGUOUS · INFERRED: 730 edges (avg confidence: 0.87)
- Token cost: 274,798 input · 0 output

## Community Hubs (Navigation)
- Guide Shot Builder
- Cage Assembly Steps and Parts
- Annotation Sheet Drawing
- Cage CAD Builder
- Settings Page Script
- Cage Review and Work Steps
- Sky Vector Computation
- Rotary Encoder and Arduino Fakes
- Settings Record Core
- Settings Page Phone Screenshots
- Wiring Card and Breadboard
- Sky Spike Client
- Place Storage
- WiFi Portal Firmware
- Print Profiles and Plates
- Sky Client Interface
- Schedule Runtime
- IR Replay Screen
- Projector IR Screens
- Schedule Host Tests
- IR Record Screen
- Fusion Scripts and Fastener Placement
- IR Edit Screen
- Tests Readme and Spikes
- Time Zone Conversion
- Settings Page Guide
- IR Profile Build and Storage
- IR Sequence and Key Model
- Time Zone Table Builder
- Schedule State Machine
- IR Build Screen
- Settings Page Build and Look
- Komorebi Engine
- Host Test Suites
- Enclosure Design Language
- Settings Page Checks
- Projector IR Readme and Screenshots
- Portal Save Outcomes
- IR Holder Renders
- Settings Form and Schedule Window
- IR Record Screen and Learning Program
- Flash Rule and the Sigh
- Portal Save Validation
- Evening Schedule Spec
- IR Tool Build and Troubleshooting
- Sky Place Setting
- Projector IR Checks
- Cage Front Grill and Underside Render
- Pico Serial Link
- Sky Client Jobs
- Dapple State
- IR Checks Screen
- Portal Host Tests
- Firmware Build and Flash
- Release Script and Ready-made Firmware
- Portal Form Fields
- IR Config Block Writer
- IR Tool Screens and Profile Data
- Clock From the Device
- IR Save Screen
- Readme Firmware Module Map
- Sky-Answering Lamp Model
- Settings Page Mock Lamp
- Wiring Diagram
- Sky Client Status
- Fusion Script Routines
- Settings Page Build Script
- Render Passes
- Portal Closer Timer
- Sky Spike Jobs
- Edit Screen Dialogs
- Projector IR Codes and Spikes
- Projector IR Control
- Flash Storage Records
- Port Bay Assembly Steps
- Schedule Bench Tests and Troubleshooting
- Portal State
- Zone Change Record
- Schedule Start Reasons
- Weather Fields
- Projector IR Tool Spec
- IR Profiles Screen
- Sky Spike Weather Fields
- Frame Pipeline Diagram
- Cage Top Render
- Encoder Parameters
- Resting State Decisions
- Local Time Fields
- Exploded Enclosure Render
- Seams, Straps and Print Files
- Buck Converter Fitted
- Portal Output Writer
- Location Fields
- WiFi Portal Interface
- Graphify Project Rules
- Mood Button Diagram
- Cage Frames and Supports Notes
- Design Principles and Doscher References
- Modules Assembly Step
- Enclosure Rules and Workflow
- Assembly Hero Render
- Controls Exploded View
- Frames Exploded View
- Terminal Block Exploded View
- Portal Network List
- Checks Screen Screenshot
- Blower and Port End Frame Steps
- Bench Assembly Steps
- Blower Exploded View
- Frames Fitted Render
- Buck Cradle Before Render
- Wago Exploded View
- Top Plates Exploded View
- Portal Core Types
- Profiles Screen Screenshot
- Zone Rule Parser
- City Table Builder
- Fritzing Breadboard Diagram
- Front Grill and Design Log
- Floor Exploded View
- Projector Fitted Render
- Projector Bay Before Render
- Terminal Splitter Render
- Terminal Bay Before Render
- Wago Fitted Render
- Top Fitted Render
- Front Grill Exploded View
- Cage Blower Render
- Cage Fasteners and Checks
- Schedule Header and Key Actions
- Edit Screen Screenshot
- Replay Ready Screenshot
- Install Confirm Dialog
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
- Render and Projector Headers
- WiFi Credentials Record
- Sky Vector Fields
- Learning Link Protocol
- Projector IR Entry Point
- Mock Lamp HTTP Handler
- Sky Spike Vector Fields
- Floor Before Render
- Port End Fitted Render
- Port End Exploded View
- Top Before Render
- Grill Fitted Render
- Underside Modules Fitted Render
- Cage Front-Right Render
- Cage Rear-Left Render
- Cage Side View Render
- Cage WAGO Holder and Boards
- Top Plate Part Render
- Fade States
- Offset Range Fields
- Offset Fields
- Build Done Screenshot
- Renderer Architecture
- Save Request and Settings Record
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
- Buck Converter Tray Render
- Blower Bracket Part Render
- Schedule Clock Fields
- Sky Job States
- IR Save Screenshot
- Portal Old Credentials Test
- Sky Spike Job States
- End Frames Figure
- Floor Plates Figure
- Top Plates Figure
- Blower Before Render
- Floor Plate Part Render
- Port Floor Plate Part Render
- Rear Frame Render
- Light Sensor Plate Part Render
- Sky Job Kinds
- Release Script
- Sky Spike Job Kinds
- Captive Portal Sign-in Screenshot
- Buck Clamp Bar Render
- Portal Host Test Runner
- Schedule Host Test Runner
- Settings Host Test Runner
- Sky Host Test Runner
- Projector IR Package

## God Nodes (most connected - your core abstractions)
1. `Building the cage (ASSEMBLY.md build guide)` - 97 edges
2. `SkyClient` - 74 edges
3. `SkyClient` - 58 edges
4. `KomorebiEngine` - 37 edges
5. `EditScreen` - 37 edges
6. `Enclosure README (index of the printed open cage)` - 37 edges
7. `ReplayScreen` - 33 edges
8. `Komorebi box cage: working notes (CAGE.md)` - 33 edges
9. `tests README: DVI and WiFi setup notes` - 33 edges
10. `Sequence` - 32 edges

## Surprising Connections (you probably didn't know these)
- `Changes to main/ (protocol-generic sending and the markers)` --references--> `send()`  [INFERRED]
  projector_ir/SPEC.md → main/projector.cpp
- `The firmware checks everything again (400 with the wrong field's name)` --references--> `checkSave()`  [INFERRED]
  settings_page.md → main/portal_core.cpp
- `What changes in main/` --references--> `boot()`  [EXTRACTED]
  evening_schedule.md → main/projector.cpp
- `Off time sequence (fade out, projector off presses, restart into Resting)` --references--> `offBusy()`  [EXTRACTED]
  evening_schedule.md → main/projector.cpp
- `The protocol is a name, resolved in main/projector.cpp` --references--> `protocolByName()`  [INFERRED]
  projector_ir/SPEC.md → main/projector.cpp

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
- **DVI-live constraints and the sigh: flash and WiFi only before the video starts** — readme_flash_rule, readme_wifi_traffic_rule, readme_sigh, readme_watchdog_scratch_registers, tests_readme_the_sigh, tests_readme_dvi_live_constraints, tests_readme_flash_writes_before_display_begin, sky_place_restart_after_p [EXTRACTED 1.00]
- **Frame pipeline: lookup tables, paletted framebuffer, dapple stamps, slow sines, vignette, vsync swap** — readme_lookup_table_renderer, readme_paletted_framebuffer, readme_dapple_stamps, readme_slow_sine_motion, readme_fresh_constellation, readme_vignette_pass, readme_swap_vsync [EXTRACTED 1.00]
- **Setting a sky place: p command, scratch registers, restart, geocoding lookup, EEPROM record, setPlace** — sky_place_p_command, sky_place_schedule_key_reader, sky_place_scratch_registers, sky_place_restart_after_p, sky_place_place_boot, sky_place_open_meteo_geocoding, sky_place_eeprom_place_record, sky_place_setplace [EXTRACTED 1.00]
- **Two-state schedule by the clock: Running and Resting, every change a restart, state in the scratch registers** — evening_schedule_running_state, evening_schedule_resting_state, evening_schedule_schedule_window, evening_schedule_switch_on, evening_schedule_off_time_sequence, evening_schedule_run_now_by_hand, evening_schedule_state_change_is_a_restart, evening_schedule_powman_scratch_registers [EXTRACTED 1.00]
- **How the lamp gets and keeps a valid clock: NTP, the device that saves, the always-on timer, the TZ rule, and running all the time without one** — evening_schedule_ntp_sync, evening_schedule_clock_from_device, settings_page_clock_from_the_device, evening_schedule_always_on_timer, evening_schedule_valid_clock_mark, evening_schedule_posix_tz_rule, evening_schedule_no_clock_fallback [INFERRED 0.85]
- **Save flow from the page to flash: POST /save, the firmware's checks, the records, the WiFi tried before it replaces the old one** — settings_page_post_save, settings_page_now_field, settings_page_firmware_checks_everything_again, settings_page_record_set1, settings_page_record_try1, settings_page_record_magic_and_checksum, settings_page_new_wifi_tried_before_it_replaces, settings_page_flash_written_before_video_only [INFERRED 0.85]

## Communities (208 total, 20 thin omitted)

### Community 0 - "Guide Shot Builder"
Cohesion: 0.07
Nodes (40): add(), arrows(), base(), bench_step(), box(), cage_step(), camera(), comes() (+32 more)

### Community 1 - "Cage Assembly Steps and Parts"
Cohesion: 0.04
Nodes (55): Building the cage (ASSEMBLY.md build guide), Step pictures: before, exploded, after, with solid and dashed rings, Control panel plate with chamfered slots and round holes, Assembly render: s1 controls, before (bare control panel), White circle markers at both ends of the upper-left slot, Brass threaded inserts in the panel's rear flange, F1 M3x8 screw (part render: black cylinder-head screw, threaded shank), f2-m3x12 part render: black M3x12 cylindrical-head screw (+47 more)

### Community 2 - "Annotation Sheet Drawing"
Cohesion: 0.07
Nodes (15): beyond(), Camera, cells(), crops(), crosses(), dot(), font(), group_of() (+7 more)

### Community 3 - "Cage CAD Builder"
Cohesion: 0.11
Nodes (35): _appearance(), buck_tray(), chamfer_edge(), cut(), cut_ports(), cyl(), derived(), end_frame() (+27 more)

### Community 4 - "Settings Page Script"
Cohesion: 0.11
Nodes (51): alive(), ask(), askState(), choose(), chosen(), clearErrors(), clockIn(), closePage() (+43 more)

### Community 5 - "Cage Review and Work Steps"
Cohesion: 0.07
Nodes (41): Cage render 07: buck converter tray (CAD view), Buck tray with corner brackets locating the board edges, Brass threaded inserts in the cage, Buck converter module (4R7 inductor, trimpot, 8-pin regulator IC), Socket head cap screws holding the tray tabs, BH1750 light sensor (dome), 30 mm radial blower for the projector's heat sink, Blower holder: bracket (+33 more)

### Community 6 - "Sky Vector Computation"
Cohesion: 0.09
Nodes (38): clamp01(), computeVector(), decay(), deg(), findKey(), jsonNumber(), jsonObject(), jsonString() (+30 more)

### Community 7 - "Rotary Encoder and Arduino Fakes"
Cohesion: 0.06
Nodes (34): ClickButton, Event, CLICK, HOLD, NONE, holdMs_, pin_, pressedAt_ (+26 more)

### Community 8 - "Settings Record Core"
Cohesion: 0.09
Nodes (37): begin(), changeDay(), checksum(), clockTime(), digit(), ends(), firstWrong(), formatTime() (+29 more)

### Community 9 - "Settings Page Phone Screenshots"
Cohesion: 0.07
Nodes (37): Phone screenshot: komorebi settings page, lamp tab, Captive portal sign-in view ("Sign in to komorebi", 192.168.4.1), ~/hours/ window: on from 04:00 PM, off at 09:00 PM, "On for 5 hours.", "~ $ save-settings" window (top edge visible at the bottom of the screen), ~/sky/ window: "The light answers the real sky of this place." automatic (where the lamp is) or a city, Status dot (green) in the page header, ~/time-zone/ window: Europe/Berlin, local time readout, "change time zone" button, ~/weekends/ window: "on, like every day" or "off on saturday and sunday" (+29 more)

### Community 10 - "Wiring Card and Breadboard"
Cohesion: 0.08
Nodes (37): Wiring Card (wiring_card.html), 3V3 OUT (pin 36), not the 3V3_EN pad (pin 37), BH1750 light sensor (SDA GP2, SCL GP3), Buck converter, CommitMono font, 400 and 700 (embedded woff2), Connections tables (part / pin, Pico 2 W, physical pin), DC jack, Diode between buck +VOUT and Pico VSYS (+29 more)

### Community 11 - "Sky Spike Client"
Cohesion: 0.05
Nodes (24): SkyClient, BUF, client_, consecFail_, downSinceMs_, due_, ipHost_, ipPath_ (+16 more)

### Community 12 - "Place Storage"
Cohesion: 0.08
Nodes (37): boot(), checksum(), clearRequest(), forget(), getText(), httpGet(), Info, cc (+29 more)

### Community 13 - "WiFi Portal Firmware"
Cohesion: 0.08
Nodes (29): , K_AUTO, K_COORDS, K_NAME, clearTry(), WifiPortal::boot(), drop(), End (+21 more)

### Community 14 - "Print Profiles and Plates"
Cohesion: 0.15
Nodes (39): Cage (3D-printed enclosure cage), Original Prusa MINI & MINI+ (180 x 180 x 180 mm), Shared print profile (0.15 mm layers, 25 % gyroid, PLA), 01 Cage floor plate (print sheet), Prusament PLA filament, PrusaSlicer 2.9.7, 02 Cage floor plate port (print sheet), 03 Cage top plate (print sheet) (+31 more)

### Community 15 - "Sky Client Interface"
Cohesion: 0.06
Nodes (26): SkyClient::localNow(), SkyClient::localNow(), SkyClient, BUF, client_, consecFail_, downSinceMs_, due_ (+18 more)

### Community 16 - "Schedule Runtime"
Cohesion: 0.15
Nodes (27): Build steps (spec, clock, resting, off time, switch-on, bench tests, docs, run now by hand), aonTime(), carryRunByHand(), clearFlag(), clockAfterBoot(), clockFromDevice(), clockKept(), fmtLocal() (+19 more)

### Community 17 - "IR Replay Screen"
Cohesion: 0.12
Nodes (3): ReplayScreen, second(), seconds()

### Community 18 - "Projector IR Screens"
Cohesion: 0.15
Nodes (3): header(), footer_text(), Replay tally rules (restarts on a change that changes what gets sent)

### Community 19 - "Schedule Host Tests"
Cohesion: 0.11
Nodes (22): decideStart(), startStep(), testStartPaths(), Unit, byHand, fresh, hotspot, keptClock (+14 more)

### Community 20 - "IR Record Screen"
Cohesion: 0.10
Nodes (4): Recording, Row, RecordScreen, seconds()

### Community 21 - "Fusion Scripts and Fastener Placement"
Cohesion: 0.11
Nodes (21): run(), local_seat(), main(), placement(), CAD data and picture scripts (cad/README.md), Alan Wrench (hex key model, parked and switched off), guide-venv (Pillow and numpy through uv, not the system Python), komorebi-assembly-guide (Fusion file for the assembly pictures) (+13 more)

### Community 22 - "IR Edit Screen"
Cohesion: 0.12
Nodes (4): EditScreen, done(), done(), seconds()

### Community 23 - "Tests Readme and Spikes"
Cohesion: 0.11
Nodes (27): BOOTSEL drag-and-drop UF2 flashing (RP2350 drive), Build and flash, Raspberry Pi Pico/RP2040/RP2350 Arduino core (Earle Philhower), Enclosure (cage with the projector), flash.sh (compile and flash any sketch, macOS arduino-cli), Komorebi Bokeh Stick (ambient light installation), 8-bit paletted double-buffered framebuffer (DVIGFX8), Pico DVI Sock (Luke Wren CC0 design) (+19 more)

### Community 24 - "Time Zone Conversion"
Cohesion: 0.16
Nodes (29): changeDay(), changeUtc(), civilFromDays(), dayOf(), daysFromCivil(), dstAt(), hasWindow(), inWindow() (+21 more)

### Community 25 - "Settings Page Guide"
Cohesion: 0.11
Nodes (29): Settings page, Between page and firmware (HTTP protocol), Buttons ('surprise me' and encoder actions), Captive portal (DNS answers every name, unknown addresses redirect to the page), Closing (3 minutes with nobody on it, 15 minutes at most with an open page), No settings saved: the values in config.h count, Hold 'surprise me' for 3 s opens the settings, Host tests (tests/settings_host, tests/portal_host, tests/schedule_host) (+21 more)

### Community 26 - "IR Profile Build and Storage"
Cohesion: 0.11
Nodes (12): build_komorebi(), from_dict(), step(), _key_to_dict(), known_names(), known_power_keys(), load_all(), name_problem() (+4 more)

### Community 27 - "IR Sequence and Key Model"
Cohesion: 0.12
Nodes (4): picked(), Key, Sequence, Step

### Community 28 - "Time Zone Table Builder"
Cohesion: 0.13
Nodes (10): _change(), check(), Clock, _hours(), make_table(), offered_names(), parse_rule(), read_zone_files() (+2 more)

### Community 29 - "Schedule State Machine"
Cohesion: 0.10
Nodes (25): fresh(), has(), ours(), Plan, enabled, offMin, skipWeekends, startMin (+17 more)

### Community 31 - "Settings Page Build and Look"
Cohesion: 0.13
Nodes (17): flash.sh script, usage(), One accent, green; red for errors only, amber for what is not saved, CAN design language (windows titled like file paths, mono type, lowercase labels, one accent colour), The CAN look tested (36455 bytes gzipped, mock.py, Pixel over the real hotspot, fresh reviewer), Change the page (build, then flash), GET /state (what is saved and what was found, JSON), Page size limit: 60000 bytes gzipped (+9 more)

### Community 32 - "Komorebi Engine"
Cohesion: 0.09
Nodes (12): KomorebiEngine, announceParam_, announceT0_, d_, disp_, fade_, lastContrast_, lastGainQ_ (+4 more)

### Community 33 - "Host Test Suites"
Cohesion: 0.19
Nodes (11): parseZone(), localIs(), main(), show(), testLocalTime(), testRules(), testSystemZones(), testWallClock() (+3 more)

### Community 34 - "Enclosure Design Language"
Cohesion: 0.18
Nodes (12): Projector (YG300), Enclosure design language (DESIGN_LANGUAGE.md), assets/doscher: 32 private reference images, kept out of git, Cluster Deck (Doscher, 2020), Jay Doscher (reference builder, doscher.com), Meshtastic enclosure (Doscher, 2024), N100 Obelisk (Doscher, 2024), Open questions of the design language (+4 more)

### Community 35 - "Settings Page Checks"
Cohesion: 0.12
Nodes (12): base36(), city_table(), valid_cc(), valid_coord(), valid_now(), valid_pass(), valid_place_name(), valid_rule() (+4 more)

### Community 36 - "Projector IR Readme and Screenshots"
Cohesion: 0.10
Nodes (18): projector_ir Build and flash screen, build in progress (screenshot), arduino-cli compile for rp2040:rp2040:rpipico2w, Build and flash komorebi with a projector profile, projector_ir block in main/config.h, yg300-kleinanzeigen profile (YG300 mini projector), Edit Screen (next step after recording), "HDMI OK" Test Picture, NEC IR Codes (Power 0xA8, Source 0x97, Up 0x95, OK 0x9E) (+10 more)

### Community 37 - "Portal Save Outcomes"
Cohesion: 0.10
Nodes (19): Head, Fine, NotAForm, TooLong, PlaceDo, Auto, Keep, Set (+11 more)

### Community 38 - "IR Holder Renders"
Cohesion: 0.09
Nodes (22): CAD render: IR holder seen from outside the cage, Cage side wall with slotted openings, IR holder (screw-on bracket with window), Knurled rotary knob with triangle pointer, Raspberry Pi Pico board (silkscreen pins visible), Red push button, CAD render: IR holder seen from inside the cage, Brass threaded inserts beside the IR holder (+14 more)

### Community 39 - "Settings Form and Schedule Window"
Cohesion: 0.12
Nodes (20): BH1750 light sensor (not used, stays wired), Schedule block in config.h (SCHEDULE_ENABLED, SCHEDULE_START, SCHEDULE_OFF, SCHEDULE_SKIP_WEEKENDS, SCHEDULE_TIMEZONE), The first plan: start by the light sensor (dropped), Light levels measured with the BH1750, Local time from a POSIX TZ rule (SCHEDULE_TIMEZONE, Berlin by default), Schedule window (start time 16:00, off time 21:00, may run past midnight), Weekend skip (Saturday and Sunday stay resting, for the office), GeoNames cities15000 (CC BY 4.0) (+12 more)

### Community 40 - "IR Record Screen and Learning Program"
Cohesion: 0.13
Nodes (14): Edit warnings (short wait, long wait, cannot be sent), Test picture "HDMI OK" (frame and four colour bars), Held keys (held about 0.3 s or longer), IR LED on GP21 (940 nm, anode on pin 27, no resistor), IR noise ignored (stray signals counted, not shown as keys), IR receiver on GP22 (VS1838B, VCC on 3V3 OUT), Learning program (ir_learning) on the Pico, Unknown remotes kept as raw timings (protocol RAW) (+6 more)

### Community 41 - "Flash Rule and the Sigh"
Cohesion: 0.15
Nodes (16): tests/eeprom_dvi_spike and tests/core1reset_flash_spike, Neutral fallback when the sky is unknown, Sigh (3-hourly breathe-out, reboot, fetch, breathe-in), sky.* (SkyClient: fetches, clock, keepalive, reconnects, staleness), SKY_LIVE_NET (live-traffic code path, off), tests/sky_spike (SPIKE_MODE bisect of WiFi vs video), Watchdog scratch registers (state across reboots), schedule.cpp key reader (line after p, ? prints the place) (+8 more)

### Community 42 - "Portal Save Validation"
Cohesion: 0.19
Nodes (20): checkSave(), coordinate(), digit(), digits(), Field, len, s, hasControl() (+12 more)

### Community 43 - "Evening Schedule Spec"
Cohesion: 0.16
Nodes (19): Evening schedule: spec, Switch the projector's 12 V with a logic-level MOSFET on GP20, Current draw measurements, Deep sleep (works, keeps poor time, not used), Later, not now (schedule), Off time sequence (fade out, projector off presses, restart into Resting), State in the power manager's scratch registers (powman_hw->scratch[0..5]), Resting loop (20 times a second: clock, serial keys, 8 s watchdog; one log line a minute) (+11 more)

### Community 44 - "IR Tool Build and Troubleshooting"
Cohesion: 0.14
Nodes (12): arduino-cli with rp2040 core, PicoDVI and IRremote (tested versions), Flashing through BOOTSEL and the RP2350 drive, Build and flash screen, 'w': make a profile the default in main/config.h, projector_ir terminal tool (teaches the Pico a projector's remote), Status dots (green, yellow, red, grey), uv (runs the tool, brings Python, Textual and pyserial), When something goes wrong (troubleshooting) (+4 more)

### Community 45 - "Sky Place Setting"
Cohesion: 0.23
Nodes (18): ip-api.com (city-level location from the network), place.* (which sky the unit shows, lookup, stored place), settings_page.md (guide, rules, still to test), Per-unit sky place (city list or p over serial), storage.h (record layout in the last flash sector), Place record in the EEPROM area behind the WiFi record, ip-api.com (place from the network), Limits of setting a place (+10 more)

### Community 46 - "Projector IR Checks"
Cohesion: 0.23
Nodes (12): blocking(), Check, check_cli(), check_core(), check_libs(), _cli_install_route(), new_checks(), _run() (+4 more)

### Community 47 - "Cage Front Grill and Underside Render"
Cohesion: 0.13
Nodes (16): Chamfered port and access openings in underside, Screwed-on bottom plate with access cutouts, White dome on screwed bracket (possibly sensor lens or diffuser), Cutout exposing green PCB pin header, CAD render: enclosure cage seen from underside, Round speaker on yellow panel at cage side, Central cross-shaped threaded mount boss, Cage CAD render 11: front grill slots (+8 more)

### Community 48 - "Pico Serial Link"
Cohesion: 0.15
Nodes (10): check_pico(), pico(), close_all(), find_picos(), open_learning(), PicoPort, port_exists(), Probe (+2 more)

### Community 49 - "Sky Client Jobs"
Cohesion: 0.19
Nodes (7): SkyClient::haveTime(), SkyClient::prepareRadioForDvi(), SkyClient::serviceJob(), SkyClient::tick(), SkyClient::weatherAgeHours(), SkyClient::serviceJob(), SkyClient::tick()

### Community 50 - "Dapple State"
Cohesion: 0.11
Nodes (19): Dapple, act, ax1, ax2, ay1, ay2, bf, bp (+11 more)

### Community 52 - "Portal Host Tests"
Cohesion: 0.25
Nodes (12): netsHas(), stateJson(), Form, v, good(), hex(), main(), oldChecksum() (+4 more)

### Community 53 - "Firmware Build and Flash"
Cohesion: 0.16
Nodes (8): build_learning(), BuildError, _compile(), _drive_roots(), _env(), find_drive(), flash(), find_cli()

### Community 54 - "Release Script and Ready-made Firmware"
Cohesion: 0.16
Nodes (18): The clock from the device (a lamp without WiFi takes the time from the phone or computer that saves), komorebi hotspot (captive portal), komorebi_yg300-aliexpress.uf2 (lamp sends Power, then Source, Up and OK), komorebi_yg300-kleinanzeigen.uf2 (lamp sends only Power), page_data.h (settings page as bytes, written by settings_page/build.py), portal_core.* (hotspot rules without hardware, host-tested), PROJECTOR_SELECT_INPUT / PROJECTOR_INPUT_SEQUENCE (keys that pick HDMI), Ready-made firmware (UF2 files in the latest GitHub release) (+10 more)

### Community 55 - "Portal Form Fields"
Cohesion: 0.12
Nodes (17): , F_CC, F_COUNT, F_KEEP_PASS, F_LAT, F_LON, F_NAME, F_NOW (+9 more)

### Community 56 - "IR Config Block Writer"
Cohesion: 0.20
Nodes (8): BlockError, current(), find(), _hex(), _ident(), render(), write(), answered()

### Community 57 - "IR Tool Screens and Profile Data"
Cohesion: 0.24
Nodes (15): Checks screen (can this computer do the job?), Edit screen (timeline: Power and Input groups), Power and input profile (Power, then the keys that pick HDMI), power_off: Power once, or twice when the projector asks to confirm, Power only profile (projector finds HDMI by itself), Profile JSON files (profiles/, one per projector), Profiles screen (home), Replay screen (+7 more)

### Community 58 - "Clock From the Device"
Cohesion: 0.23
Nodes (15): Always-on timer keeps the time across restarts (aon_timer_set_time), WiFi join failure (status 4) caused by an extra 4 s wait at boot, A lamp without WiFi gets its clock from the device that saves on the settings page (2026-12-22), No clock (no WiFi, no NTP, none from a device that saved): running all the time, NTP at every switch-on and every start of Running, Step 2 test (clock, always-on timer across restarts), Step 5 test (switch-on inside and outside the window, no clock), Switch-on decision (inside window: Running; outside: Resting, no IR) (+7 more)

### Community 60 - "Readme Firmware Module Map"
Cohesion: 0.17
Nodes (15): Clock from NTP kept in the RP2350 always-on timer, controls.* (RotaryEncoder ISR quadrature + ClickButton grammar), Evening schedule (on at 16:00, off at 21:00), evening_schedule.md (schedule spec), Fresh constellation (ADC-seeded RNG re-deal), KY-040 rotary encoder, main.ino (thin orchestrator), projector.* (IR keys that switch the projector on, to HDMI, and off) (+7 more)

### Community 61 - "Sky-Answering Lamp Model"
Cohesion: 0.20
Nodes (16): Complement mode (default), Double press switches complement / mirror, Encoder parameters: warmth / breeze / density / contrast, A lamp that answers the sky (sky model), main/config.h (pins, limits, tuning constants, IR sequence, schedule, sky sources), Mirror mode, NTP (clock), Open-Meteo (weather, sunrise and sunset, time offset) (+8 more)

### Community 62 - "Settings Page Mock Lamp"
Cohesion: 0.17
Nodes (3): Lamp, main(), scenario()

### Community 63 - "Wiring Diagram"
Cohesion: 0.30
Nodes (14): Wiring diagram and connection tables, BH1750 light sensor, Buck converter, DC jack, Series diode (buck +VOUT to VSYS), Pico DVI Sock (HDMI output), Cooling fan, IR LED 5 mm 940 nm (+6 more)

### Community 64 - "Sky Client Status"
Cohesion: 0.29
Nodes (4): SkyClient::sun(), SkyClient::vector(), SkyClient::sun(), SkyClient::vector()

### Community 65 - "Fusion Script Routines"
Cohesion: 0.25
Nodes (13): main(), apply(), setv(), walk(), find(), gather(), paint(), say() (+5 more)

### Community 66 - "Settings Page Build Script"
Cohesion: 0.24
Nodes (8): header(), js_text(), main(), packed(), page(), read(), zone_table(), table_text()

### Community 68 - "Portal Closer Timer"
Cohesion: 0.16
Nodes (10): Closer, forgottenMs_, lastSign_, lastTouch_, nobodyMs_, seen_, Why, Forgotten (+2 more)

### Community 69 - "Sky Spike Jobs"
Cohesion: 0.20
Nodes (3): SkyClient::haveTime(), SkyClient::prepareRadioForDvi(), SkyClient::weatherAgeHours()

### Community 71 - "Projector IR Codes and Spikes"
Cohesion: 0.22
Nodes (12): IR LED on GP21, Optional IR receiver (VS1838B) on GP22 for tests/ir_capture, IRremote library, Projector: HDMI at power-on (IR key sequence), projector_ir terminal tool, PROJECTOR_OFF_PRESSES (Power presses to switch the projector off), Projector profiles (projector_ir/profiles/*.json: yg300-aliexpress, yg300-kleinanzeigen), ir_capture spike: reads the YG300 remote with an IR receiver on GP22 (+4 more)

### Community 72 - "Projector IR Control"
Cohesion: 0.24
Nodes (6): boot(), irBegin(), protocolByName(), send(), switchOff(), tick()

### Community 73 - "Flash Storage Records"
Cohesion: 0.23
Nodes (9): begin(), commit(), get(), put(), WiFi record KOM1 (at 0, 108 bytes), Each record has a magic number and a checksum; a save writes all records once, Place record PLC1 (at 128, 52 bytes), WiFi-to-try record TRY1 (at 384, 108 bytes) (+1 more)

### Community 74 - "Port Bay Assembly Steps"
Cohesion: 0.21
Nodes (12): Buck clamp bar (Buck converter holder: clamp bar), Buck converter, Buck tray (Buck converter holder: tray), Step 6.1: Terminal block, Step 6.2: Wagos, Step 6.3: Buck converter, Step 6: Port bay, Terminal block (+4 more)

### Community 75 - "Schedule Bench Tests and Troubleshooting"
Cohesion: 0.19
Nodes (9): Bench tests (Kleinanzeigen YG300 on the wall, 2026-11-29), Projector by IR only (Power, then input keys from the profile), PROJECTOR_OFF_PRESSES / PROJECTOR_OFF_GAP_MS (Power once or twice to switch off), Remote use makes the Pico's idea of the projector wrong, AliExpress YG300 projector (Power once to switch off), Kleinanzeigen YG300 projector (Power twice, 1.5 s apart, asks to confirm), The lamp cannot see the projector, Still to test (open as of 2026-12-22) (+1 more)

### Community 76 - "Portal State"
Cohesion: 0.15
Nodes (13): State, failed, hasPlace, lat, lon, nets, offMin, placeCc (+5 more)

### Community 77 - "Zone Change Record"
Cohesion: 0.17
Nodes (13): Change, at, day, kind, month, wday, week, digit() (+5 more)

### Community 78 - "Schedule Start Reasons"
Cohesion: 0.15
Nodes (13): Start, byHand, offFirst, power, run, why, Why, AllDay (+5 more)

### Community 79 - "Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 80 - "Projector IR Tool Spec"
Cohesion: 0.26
Nodes (11): projector_ir spec (decisions and build log), Build order (nine steps, each built and tested before the next), Building and flashing (compile, 1200 baud, wait for the drive, copy), Changes to main/ (protocol-generic sending and the markers), Cold-boot rule: keys only after a real power-on, Power in setup() before WiFi, The block in config.h between the projector_ir markers, PROJECTOR_OFF_PRESSES and PROJECTOR_OFF_GAP_MS, PROJECTOR_POWER, PROJECTOR_SELECT_INPUT and PROJECTOR_INPUT_SEQUENCE (+3 more)

### Community 82 - "Sky Spike Weather Fields"
Cohesion: 0.15
Nodes (13): Weather, cloud_pct, gust_kmh, is_day, precip_mm, sunrise_min, sunset_min, temp_c (+5 more)

### Community 83 - "Frame Pipeline Diagram"
Cohesion: 0.30
Nodes (12): Additive blit (stamp sprite, saturate), Once at boot (setup), 16 dapples (random params), Frame pipeline diagram (boot setup and per-frame loop), Entropy seed (16 ADC reads), Every frame loop (~60x per second), Palette + sprite (256 colors, 96px blob), Per-dapple math (position, light, shape) (+4 more)

### Community 84 - "Cage Top Render"
Cohesion: 0.24
Nodes (12): Six brass threaded inserts around a round opening, Green circuit boards inside the cage, Knurled knob protruding behind the cage, Lever-style wire connectors (blue and red levers), Enclosure cage CAD render, top view (cage-04-top), Two round openings in the right top plate, Socket head cap screws fastening the frame, Speaker partly visible at the lower edge (+4 more)

### Community 85 - "Encoder Parameters"
Cohesion: 0.17
Nodes (10): Param, Breeze, Contrast, Density, Warmth, Params, breeze, contrast (+2 more)

### Community 86 - "Resting State Decisions"
Cohesion: 0.20
Nodes (12): decideResting(), RestingGo, Pass, Rest, Start, RestingIn, clock, enabled (+4 more)

### Community 87 - "Local Time Fields"
Cohesion: 0.17
Nodes (12): Local, day, dayNumber, dst, hour, minute, month, name (+4 more)

### Community 88 - "Exploded Enclosure Render"
Cohesion: 0.31
Nodes (11): 3D Enclosure Render: Assembled and Exploded Views, Enclosure Bottom Plate with Board Supports, Cylindrical Button Plunger through Lid, Translucent Three-Part Device Enclosure, Enclosure Middle Shell with Side Connector Cutout, Raspberry Pi Pico W Style Board, Tactile Push Button, Rotary Encoder Module (+3 more)

### Community 89 - "Seams, Straps and Print Files"
Cohesion: 0.20
Nodes (8): Seam strap (Cage: seam strap, printed twice), Step 7: Top, Top plate (Cage: top plate), Top plate, port (Cage: top plate, port), Kuiper Deck (Doscher, 2021), Mil-Plastic deck (Doscher, 2020), Quick Kit 2024 editions, incl. Quick Kit Mini (Doscher, 2023), PrusaSlicer 2.9.7 profile: Prusa MINI, 0.15mm QUALITY, 25 % gyroid, 5 mm brim, Prusament PLA

### Community 90 - "Buck Converter Fitted"
Cohesion: 0.25
Nodes (11): Black circuit board by the back wall with knurled knob outside, Buck converter module (4R7 inductor, trim pot), Screwed-down buck converter cradle, Blue and red lever distribution block, Enclosure corner with printed floor and side walls, Green controller boards with white connectors, Brass threaded inserts, Lever-nut wire connectors (orange levers) (+3 more)

### Community 91 - "Portal Output Writer"
Cohesion: 0.31
Nodes (5): Out, cap, full, n, p

### Community 92 - "Location Fields"
Cohesion: 0.18
Nodes (9): Location, city, lat, lon, utc_offset_s, valid, SunPos, azimuth_deg (+1 more)

### Community 94 - "Graphify Project Rules"
Cohesion: 0.31
Nodes (9): graphify skill (.claude/skills/graphify/SKILL.md), /graphify trigger, graphify-out/graph.json knowledge graph, graphify-out/GRAPH_REPORT.md, graphify structural lookups (def, callers, callees, chain, importers, tests, outline), graphify query / path / explain / section, graphify project rules, graphify update . (after modifying code) (+1 more)

### Community 95 - "Mood Button Diagram"
Cohesion: 0.38
Nodes (7): 16 dapples (anchors, sizes, speeds, phases), Debounce (50 ms, edge only), Surprise Me button flow diagram, Engine and palette (unchanged), Entropy re-seed from 16 stirred ADC reads, New deal (fade out, reseed, fade in), Surprise me button (GP6, pin 9 to GND)

### Community 96 - "Cage Frames and Supports Notes"
Cohesion: 0.31
Nodes (9): Controls: encoder with knob, button, DC socket (held by their own nuts), End frame (Cage: end frame), IR outer cap (IR holder: outer cap, with the receiver), Rear frame (Cage: rear frame), Rear frame, port (Cage: rear frame, port), Step 1.2: Controls and IR holder, Step 1: On the bench, Step 3: Frames onto the floor (+1 more)

### Community 97 - "Design Principles and Doscher References"
Cohesion: 0.29
Nodes (7): End frame, port (Cage: end frame, port), ARM Terminal (Doscher, 2020), ARM Terminal 2, the Cube (Doscher, 2023), Compute Unit (Doscher, 2026), ARM Terminal v4, Flat Hack (Doscher, 2024), Open Frame computer (Doscher, 2020), Recovery Kit 3 (Doscher, 2026)

### Community 98 - "Modules Assembly Step"
Cohesion: 0.27
Nodes (9): Floor plate (Cage: floor plate), Floor plate, port (Cage: floor plate, port), Light sensor (dome out, in a module port), M3 x 12 cap head screw (4, through a module and a plate), M3 x 6 cap head screw (6), Sensor module plate (Light sensor module: plate), Step 2: Floor, Step 9: Modules (+1 more)

### Community 99 - "Enclosure Rules and Workflow"
Cohesion: 0.24
Nodes (10): IR inner block (IR holder: inner block, with the LED), cad/assembly_steps.json (step of every part and fastener row), Thirteen cage pictures (cage-01 to cage-13 screenshots), cad/fasteners.json (131 fasteners, one row each), Follow in this order: workflow for changing the cage, cad/guide_model.json (every occurrence of komorebi-box, 737 rows), Fusion design komorebi-box (brings parts together, holds the Fasteners component), Fusion design komorebi-cage (the printed parts, hybrid design) (+2 more)

### Community 100 - "Assembly Hero Render"
Cohesion: 0.27
Nodes (10): Enclosure assembly hero render (isometric CAD view), Assembled open-frame device enclosure, Internal electronics boards with button-like controls, Side-mounted round speaker driver, Socket head cap screw fasteners, Brass threaded inserts around the top openings, Top plate with cutouts, two round openings and threaded inserts, Triangulated truss side panel (+2 more)

### Community 101 - "Controls Exploded View"
Cohesion: 0.38
Nodes (10): Red push button with panel nut (callout 2), DC power socket (callout 3), S1 controls exploded assembly diagram, Rotary encoder with knurled knob (callout 1), Hex key driving the M3 screws, IR block (callout 4), IR cap (callout 5), 2x M3x12 socket head screws (callout 6) (+2 more)

### Community 102 - "Frames Exploded View"
Cohesion: 0.42
Nodes (10): Two-piece base plate with threaded inserts, Green circuit board visible through rear frame slot, S3 frames exploded assembly view, End frame with truss cutouts (callout 2), Hex key driving screws from underneath, 8x M3x8 socket head screws (callout 3), Rear frames (callout 1), Red push button on rear frame (+2 more)

### Community 103 - "Terminal Block Exploded View"
Cohesion: 0.31
Nodes (10): Assembly Step 6: Terminal Block Exploded View, DC Barrel Jack on Rear Panel, Mounted Circuit Boards, GDSTIME Brushless DC Fan (24V 0.06A), Enclosure Frame with Brass Threaded Inserts, Hex Key (Allen Wrench), 1x M3x8 Socket Head Screw, Panel-Mount Button on Rear Panel (+2 more)

### Community 105 - "Portal Network List"
Cohesion: 0.22
Nodes (10): Net, open, rssi, ssid, Nets, at, keep, n (+2 more)

### Community 106 - "Checks Screen Screenshot"
Cohesion: 0.29
Nodes (9): Arduino command line (arduino-cli) 1.6.0, IR library (IRremote) 4.7.1, Program on the Pico: learning program, version 3, Connected Pico 2W on cu.usbmodem1131101, PicoDVI library 1.3.2, Port free check, Profiles screen (next step), Pico board support (rp2040) 6.4.0 (+1 more)

### Community 107 - "Blower and Port End Frame Steps"
Cohesion: 0.33
Nodes (8): Blower (bought part, helps the heat sink), Blower bracket (Blower holder: bracket), Blower clamp bar (Blower holder: clamp bar), DC plug adapter and HDMI plug of the projector, Step 1.3: Blower on the port end frame, Step 4: Projector, Step 5: Port end frame, Port bay: 34 mm cavity for plugs and wires

### Community 108 - "Bench Assembly Steps"
Cohesion: 0.36
Nodes (7): Heat-set insert M2.5, 4.0 hole (4), Heat-set insert M3, 4.0 hole (64), M2.5 x 5 cap head screw (4, for the Pico), M3 x 8 cap head screw (48), Pico holder (Pico holder: base), Step 1.1: Pico and rear frame, Tools: hex keys 2.5 mm and 2 mm, camera screw tool, spanner or pliers, soldering iron with insert tips

### Community 109 - "Blower Exploded View"
Cohesion: 0.42
Nodes (9): Blower Mounting Exploded Assembly Diagram (s1), GDSTIME Brushless DC Blower, 24V (step 3), Blower Bracket (step 1), 2x M3x8 Bracket Screws (step 2), Blower Clamp Bar (step 4), 1x M3x8 Clamp Screw (step 5), Hex Key, Port End Frame (+1 more)

### Community 110 - "Frames Fitted Render"
Cohesion: 0.39
Nodes (9): Split bottom plates with cutouts, cap screws and brass inserts, Two-section rectangular enclosure with slotted front panels, Green circuit board behind front slot (appears to be a Pi Pico), Red momentary push button, Assembly render s3-frames-after: enclosure seen from below, Knurled rotary knob with pointer mark, Round panel socket (possibly DC barrel jack), Small screwed bracket with rectangular opening above knob (+1 more)

### Community 111 - "Buck Cradle Before Render"
Cohesion: 0.33
Nodes (9): Empty buck converter cradle with ribs and screwed-down base, Circled brass heat-set insert on buck mount boss, Green PCBs with white connectors and USB/HDMI-type adapter, Panel-mounted DC barrel jack with solder lugs, Brass heat-set threaded inserts in enclosure frame, Lever wire connectors with blue and red levers, Rear-wall panel-mounted cylindrical component with two blade terminals, Black PCB with pin header on rear wall (+1 more)

### Community 112 - "Wago Exploded View"
Cohesion: 0.39
Nodes (9): 2x M3x8 bracket screws, 1x M3x8 clamp bar screw, GDSTIME 24V 0.06A brushless DC fan, Assembly step S6: Wago exploded view, Enclosure frame with brass threaded inserts, Hex key (Allen wrench), Wago bracket, Wago clamp bar (+1 more)

### Community 113 - "Top Plates Exploded View"
Cohesion: 0.31
Nodes (9): Assembly Step 7: Top Plates Exploded View, Enclosure Truss Frame, Hex Key, 2x M3x8 Screws (seam strap), 13x M3x8 Socket Head Screws (top plates), Mini Projector (inside enclosure), Seam Strap, Brass Threaded Inserts (+1 more)

### Community 114 - "Portal Core Types"
Cohesion: 0.22
Nodes (9): Join, New, None, Saved, Plan, hotspot, join, restartAfter (+1 more)

### Community 116 - "Profiles Screen Screenshot"
Cohesion: 0.33
Nodes (9): Build komorebi with the profile and flash it (key b), Learning program flashed onto the Pico for Record and Replay (key l), Timed NEC IR sequence: Power 3.0 s, Source 11.0 s, Up 12.5 s, OK 14.0 s after power-on, Power-only profile for a projector that finds HDMI by itself (key o), New profile by recording the remote (key n), Replay the selected profile (key enter), projector_ir Profiles screen (terminal UI), Profile yg300-aliexpress (Power and input) (+1 more)

### Community 118 - "City Table Builder"
Cohesion: 0.36
Nodes (5): choose(), fold(), main(), number(), read_geonames()

### Community 119 - "Fritzing Breadboard Diagram"
Cohesion: 0.46
Nodes (8): Fritzing breadboard wiring diagram (wiring_bb), Button wiring: GP5 (pin 7) and physical pin 9 (GP6), DVI wiring: GP12-GP19 plus GND to DVI Sock (D0, CK, D2, D1 pairs), DVI Sock HDMI breakout, Encoder wiring: SW to GP3, DT to GP4, + to 3V3 (pin 36), GND to pin 38, CLK to physical pin 8, Raspberry Pi Pico 2 W, Tactile push button, Rotary encoder module (CLK, DT, SW, +, GND)

### Community 120 - "Front Grill and Design Log"
Cohesion: 0.39
Nodes (6): 1/4-20 x 10 camera screw (no model), Front grill, slots (Cage: front grill, slots), Front grill, truss bays (Cage: front grill), Open: the assembly order is not tried on the real parts, Step 8: Front grill, Design language log (2026-11-23, 2026-11-25, 2026-11-29)

### Community 121 - "Floor Exploded View"
Cohesion: 0.50
Nodes (8): Exploded assembly view: floor plate with seam strap and buck tray (s2), Buck tray (step 3), Two-part floor plate with seam, cutouts and threaded inserts, Hex key (Allen wrench), 2x M3x6 socket head screws (step 4), 2x M3x8 socket head screws (step 2), Seam strap (step 1), Brass threaded inserts in floor plate

### Community 122 - "Projector Fitted Render"
Cohesion: 0.43
Nodes (8): Circuit board with pin headers behind the projector, Panel-mount DC barrel socket, DC plug with green screw-terminal adapter at the projector's rear, Open 3D-printed enclosure frame (base with cutouts, side rails), Small HDMI adapter board with ribbon connector on projector rear, Mini projector (white and yellow body, front lens, top buttons), Assembly step 4 render: projector seated in the open enclosure (after), Brass threaded inserts in the top rails

### Community 123 - "Projector Bay Before Render"
Cohesion: 0.29
Nodes (8): Assembly render s4: enclosure before projector install, Black PCB module on side wall, Green carrier PCB with white plug connectors, Small green board with side connector and ribbon-socket adapter, Split printed enclosure frame with threaded inserts, Floor plate mounts, holders and cutouts, Panel-mounted round button or switch, Panel-mounted jack socket

### Community 124 - "Terminal Splitter Render"
Cohesion: 0.32
Nodes (8): Assembly render s6: terminal splitter installed (after), GDSTime 24V 0.06A brushless DC fan, Panel-mount DC power jack on rear wall, 3D-printed enclosure base and frame, Brass threaded inserts and socket head screws, Lever-clamp wire splitter terminal (blue/red levers), Panel-mount button or switch on rear wall, Small PCB module with lens and pin header on rear wall

### Community 125 - "Terminal Bay Before Render"
Cohesion: 0.39
Nodes (8): Panel-mounted DC power jack with solder lugs, Upright circuit board with pin header beside the rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure frame with trussed side wall and vented floor, White-circled threaded insert on the side ledge (step 6 terminal fixing point), Assembly step 6 render: enclosure corner before terminal is fitted, Panel-mounted round component with two terminals (button or switch), Brass threaded inserts in frame bosses

### Community 126 - "Wago Fitted Render"
Cohesion: 0.36
Nodes (8): Small black circuit board mounted on rear panel, GDSTIME brushless DC fan (24V 0.06A, sleeve bearing), 3D-printed enclosure base with mounts and cutouts, Stacked orange-lever wire connectors on side wall, Rear panel jack and round fitting with solder lugs, Assembly step render: Wago splitter block placed in enclosure corner, Brass threaded heat-set inserts, Grey inline Wago-style splitter block with blue and red levers

### Community 127 - "Top Fitted Render"
Cohesion: 0.25
Nodes (8): Assembly Step 7 Render: Top Fitted (after), Small Board with Gold Connector at Projector Port, Green Circuit Board with Pin Header (under top openings), White Mini Projector with Button Panel, Black Socket Head Screws (top perimeter), Side-Facing Speaker in Yellow Block, Brass Threaded Inserts in Top Face, Skeletal Top Frame Plates

### Community 128 - "Front Grill Exploded View"
Cohesion: 0.29
Nodes (8): Assembly Step 8: Front Grill (exploded view), Front Grill, Hex Key, 8x M3x8 Socket Head Screws, Speaker in Yellow Housing, Brass Threaded Inserts, Truss Enclosure Frame, Lever Wire Connectors

### Community 129 - "Cage Blower Render"
Cohesion: 0.39
Nodes (8): Centrifugal blower fan on cage standoffs, Small regulator board with 4R7 inductor and trim pot, Open-frame internal cage with socket head screws, Panel-mount DC barrel jack with solder lugs, DC barrel plug with ribbed strain relief, Right-angle HDMI adapter board (CN-017-UP, CY), CAD render: blower mounted in the enclosure cage, Lever wire connector block (blue and red levers)

### Community 130 - "Cage Fasteners and Checks"
Cohesion: 0.29
Nodes (8): 1/4-20 x 10 camera screw into the projector's tripod thread, Checks (interference, fastener copies, bed size, clearances), Fastener models (component Fasteners in komorebi-box, 130 copies), Fasteners (131 in all), M2.5 heat-set inserts and M2.5 x 5 screws for the Pico, M3 cap head screws (48 x 8, 4 x 12, 6 x 6), M3 heat-set insert, 4.0 hole (64), Review, third round (2026-11-23, front grill)

### Community 131 - "Schedule Header and Key Actions"
Cohesion: 0.25
Nodes (6): What changes in main/, KeyAction, EndRun, None, Restart, Settings

### Community 132 - "Edit Screen Screenshot"
Cohesion: 0.32
Nodes (7): Escape Discards Changes, Input Keys: Source, Up, OK (NEC 0x00 0x97/0x95/0x9E), Key Table (code, wait, after power-on, note), Power Key (NEC 0x00 0xA8, toggle), Continue to Replay (enter), projector_ir Edit Screen (TUI screenshot), Send Key Now (x)

### Community 133 - "Replay Ready Screenshot"
Cohesion: 0.25
Nodes (6): HDMI OK test picture visual check, Pico as timed IR key sender, projector_ir Replay screen (ready state screenshot), Continue to Save step, Send selected key alone (x), Timed IR key sequence (Power 2.6 s, Source 10.4 s, Up 12.1 s, OK 13.9 s)

### Community 135 - "Rear Assembly Render"
Cohesion: 0.57
Nodes (7): Rear assembly render (3D view of inner side with labelled parts and ringed fastener positions), Dashed-ringed hole positions, mainly along the lower rail, IR block (block on the upper rail beside the port openings), Pico holder, Port rear frame (left section with round port openings), Rear frame (right section with ventilation-style slots), Solid-ringed brass inserts on upper rail, IR block and Pico holder

### Community 136 - "Controls Fitted Render"
Cohesion: 0.29
Nodes (7): S1 Controls Assembly Render (After), Control panel plate with slotted openings, Black knurled rotary knob, Red push button with hex nut, Round panel-mounted socket, Socket head screws in side bosses, Brass threaded inserts in top ledge

### Community 137 - "Pico Exploded View"
Cohesion: 0.48
Nodes (7): S1 Pico Exploded Assembly View, 4x M2.5x5 Screws (callout 3), 2x M3x8 Screws (callout 5), Pico board (callout 2), Pico Holder (callout 1), Rear Frame (callout 4), Brass Threaded Inserts in Rear Frame

### Community 138 - "Projector Exploded View"
Cohesion: 0.52
Nodes (7): Camera Screw (step 4 item 4), DC Barrel Plug with Screw Terminals (step 4 item 3), Assembly Step 4: Projector Exploded View, Printed Enclosure Frame, HDMI Plug Adapter Board (step 4 item 2), Panel-Mount DC Jack, Mini Projector (step 4 item 1)

### Community 139 - "Port End Before Render"
Cohesion: 0.33
Nodes (7): Enclosure base plates with cutouts, screw holes and round feet, Three circled holes along the plate edge at the port end, Mini projector (port end with USB, card slot, DC jack and vents), End panel with panel-mount jack and circuit boards, Assembly render s5: port end, before (underside view), Ribbon connector adapter plugged into the projector, Green screw terminal adapter at the projector port end

### Community 140 - "Buck Converter Exploded View"
Cohesion: 0.52
Nodes (7): Buck converter board (callout 1), Printed buck converter cradle in enclosure, Clamp bar (callout 2), Socket head clamp screw, Assembly step 6: buck converter exploded view, Brass heat-set threaded insert, Hex key (Allen wrench)

### Community 141 - "Wago Before Render"
Cohesion: 0.38
Nodes (7): White circle callouts around the splitter, GDSTIME 24V 0.06A brushless DC fan, 3D-printed enclosure chassis with fan and connector seats, Rear-panel jack and button with solder terminals, Assembly render s6: WAGO splitter, before view, Brass threaded inserts in enclosure frame, WAGO-style lever splitter connector (2 in, 4 out, blue/red levers)

### Community 142 - "Underside Modules Exploded View"
Cohesion: 0.43
Nodes (7): Assembly Step 9: Underside Modules Exploded View, Light Sensor Module, Sensor Plate, 2x M3x12 and 2x M3x8 Screws, Brass Threaded Inserts in Enclosure Underside, Tripod Adapter, 4x M3x6 Screws

### Community 143 - "Cage Bay Render"
Cohesion: 0.43
Nodes (7): CAD render: cage bay without top plate, Cage enclosure with slotted side walls, Electronics and connectors beside projector, GDSTIME brushless DC fan, Knurled rotary knob on side wall, Mini projector in bay (white and yellow body, button row), Red push button on side wall

### Community 144 - "Cage Front Grill Render"
Cohesion: 0.43
Nodes (7): Enclosure cage CAD render: front grill view, Lever-style wire connectors, Dual-row pin header on internal board, Screw-fastened flat panel assembly, Speaker driver in yellow housing, Top plate with circular openings and truss cutouts, Open truss-panel enclosure cage

### Community 145 - "Render and Projector Headers"
Cohesion: 0.29
Nodes (4): GET / (the page, gzipped, from flash), SunPos, azimuth_deg, elevation_deg

### Community 146 - "WiFi Credentials Record"
Cohesion: 0.33
Nodes (7): checksum(), WifiRec, check, magic, pass, ssid, wifiRecRead()

### Community 147 - "Sky Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 149 - "Projector IR Entry Point"
Cohesion: 0.38
Nodes (4): main(), on_mount(), print_checks(), --check command-line flag (checks without screens, exit code 0 or 1)

### Community 150 - "Mock Lamp HTTP Handler"
Cohesion: 0.62
Nodes (6): handler(), do_GET(), do_POST(), gone(), json(), send()

### Community 151 - "Sky Spike Vector Fields"
Cohesion: 0.29
Nodes (7): Vector, crisp, foliage, known, light, motion, warmth

### Community 152 - "Floor Before Render"
Cohesion: 0.47
Nodes (6): Dashed-ringed positions on the smaller floor piece, Floor plate cutouts (octagonal openings, round holes, slots), Enclosure floor plate CAD render with ringed hole positions (before), Solid-ringed insert positions flanking the seam, Brass threaded inserts in floor plate, Two-piece floor plate split by a seam

### Community 153 - "Port End Fitted Render"
Cohesion: 0.40
Nodes (6): CAD render: assembled enclosure seen from below and one side, Base plates with cutouts, screw heads and brass insert holes, Electronics bay with brackets and a green circuit board, Threaded panel-mount connector with hex nut at the end wall, Mini projector body with port face, vents and speaker, Side wall with diagonal truss-style openings

### Community 154 - "Port End Exploded View"
Cohesion: 0.47
Nodes (6): Assembly Step 5: Port End Frame Exploded View, Enclosure Base Plate, Hex Key (Allen Wrench), 3x M3x8 Socket Head Screws, Port End Frame, Projector Unit

### Community 155 - "Top Before Render"
Cohesion: 0.40
Nodes (6): Assembly step 7 render: open top with threaded inserts circled (s7-top-before.png), Upright circuit boards beside the projector, Dark enclosure frame with lattice-braced end wall, Small HDMI adapter boards with flat-cable connectors, Yellow and white mini projector inside the enclosure, Brass threaded inserts in the top rim (13 circled)

### Community 156 - "Grill Fitted Render"
Cohesion: 0.40
Nodes (6): Assembly render s8: enclosure after grill panel fitted, Yellow-faced module with large round aperture (speaker or lens), Slotted grill side panel (rows of chamfered vent slots), Socket head screws joining the panels, Top plate with two large round openings and threaded inserts, Truss-pattern open frame walls and top

### Community 157 - "Underside Modules Fitted Render"
Cohesion: 0.47
Nodes (6): Underside base plate with openings, White hemispherical dome module (likely motion sensor lens), Assembly step 9 render: underside with modules fitted (after), Socket head screws fastening plates and modules, Speaker in yellow side panel, Four-lug mount boss with central threaded hole

### Community 158 - "Cage Front-Right Render"
Cohesion: 0.33
Nodes (6): CAD render: enclosure cage, front-right view, Green circuit board at right end of cage, Panels joined with socket head screws, Yellow box with round speaker driver, Top plate with round openings and small mounting holes, Open truss-pattern cage frame

### Community 159 - "Cage Rear-Left Render"
Cohesion: 0.33
Nodes (5): Internal Electronics (boards and yellow and white components), Knurled Rotary Knob, Red Push Button, Cage Enclosure CAD Render (rear-left view), Round Panel Socket (likely power jack)

### Community 160 - "Cage Side View Render"
Cohesion: 0.40
Nodes (6): Circuit boards mounted inside the cage, CAD render: side view of the open-lattice cage enclosure, Screw heads protruding from the top and bottom faces, Light grey panel with horizontal slots inside the cage, Threaded fitting with hex nut at the left end of the cage, Truss-patterned side wall with diagonal braces

### Community 161 - "Cage WAGO Holder and Boards"
Cohesion: 0.40
Nodes (6): Enclosure internal cage frame, CY CN-017-UP HDMI adapter board, White lever-nut distribution block (blue and red levers), Cage render 10: WAGO holder (CAD close-up), WAGO 221 lever connectors (x4, orange levers), WAGO holder bracket

### Community 162 - "Top Plate Part Render"
Cohesion: 0.33
Nodes (6): Top plate: large chamfered rectangular window, Top plate: two cutouts split by a diagonal rib, Top plate: two chamfered slots along one edge, Top plate: two large round openings, each with small holes around it, Top plate: small through-holes around perimeter, Top Plate (p03) isometric CAD render

### Community 163 - "Fade States"
Cohesion: 0.33
Nodes (6): FadeState, Dark, Idle, In, Out, SighOut

### Community 164 - "Offset Range Fields"
Cohesion: 0.33
Nodes (6): OffsetRanges, breeze, contrast, density, exposure, warmth

### Community 165 - "Offset Fields"
Cohesion: 0.33
Nodes (6): Offsets, breeze, contrast, density, exposure, warmth

### Community 166 - "Build Done Screenshot"
Cohesion: 0.40
Nodes (5): arduino-cli compile for rp2040:rp2040:rpipico2w, builds/komorebi_yg300-kleinanzeigen.uf2, projector_ir block in main/config.h, Profile yg300-kleinanzeigen (YG300 mini projector), projector_ir TUI: Build and flash screen (build done)

### Community 167 - "Renderer Architecture"
Cohesion: 0.60
Nodes (5): Dapple stamps (additive scaled radial sprite), engine.* (KomorebiEngine: dapples, palette, fades, announcements), render.* (fx:: sprite and vignette tables, additive scaled blit), Motion as sums of slow sines, Vignette pass (edge falloff tables)

### Community 168 - "Save Request and Settings Record"
Cohesion: 0.40
Nodes (5): The firmware checks everything again (400 with the wrong field's name), Field now in POST /save (the device's clock, seconds since 1970, UTC), #done screen (title, text, more), POST /save (everything on both pages, form encoded), Settings record SET1 (at 256, 104 bytes: start, off, weekends, zone name, zone rule)

### Community 169 - "Sky Spike Location Type"
Cohesion: 0.33
Nodes (6): Location, city, lat, lon, utc_offset_s, valid

### Community 170 - "Sky Spike Offset Ranges"
Cohesion: 0.33
Nodes (6): OffsetRanges, breeze, contrast, density, exposure, warmth

### Community 171 - "Sky Spike Offsets Type"
Cohesion: 0.33
Nodes (6): Offsets, breeze, contrast, density, exposure, warmth

### Community 172 - "Printed Holders Figure"
Cohesion: 0.60
Nodes (5): Blower bracket, Buck tray, Assembly figure: printed holders (blower bracket, Wago bracket, buck tray), Brass threaded insert (circled on each holder), Wago bracket

### Community 173 - "Blower Fitted Render"
Cohesion: 0.60
Nodes (5): Assembly render: S1 blower after installation, GDSTIME 24V brushless DC blower fan, Blower mount: cradle and screwed tabs, Brass threaded inserts in frame flanges, 3D-printed truss frame panel

### Community 174 - "Pico Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render: step 1, Pico mounted (after), Raspberry Pi Pico board (mounted), Screw heads on plate face, Slotted enclosure plate with rectangular openings, Brass threaded inserts (three in side ledge)

### Community 175 - "Pico Before Render"
Cohesion: 0.50
Nodes (4): Assembly Step Render: Slotted Enclosure Plate with Marked Positions, Protruding Posts on Inner Face, Slotted Enclosure Plate, Brass Threaded Inserts (three visible on top ledge)

### Community 176 - "Floor Fitted Render"
Cohesion: 0.50
Nodes (5): Assembly render s2: enclosure floor after step (seen from underneath), Floor cutouts (octagonal openings, round holes, slots), Small strap bridging the floor seam, held by two socket-head screws, Brass threaded inserts fitted in the floor, Two-piece floor plate with centre seam

### Community 177 - "Frames Before Render"
Cohesion: 0.40
Nodes (5): Assembly render: underside of two-part plate with eight holes circled, Eight circled holes along the plate edges, Small bridge piece screwed across the plate seam with two socket screws, Brass threaded inserts in the plate underside, Two-part flat plate with cutouts and a seam (seen from below)

### Community 178 - "Grill Before Render"
Cohesion: 0.50
Nodes (5): Assembly step 8 render: enclosure before the grill is fitted, Open truss enclosure frame with screwed panels, Front fixing points (four top, four bottom, circled), Lever wire connectors (blue and red levers), Mini projector (grey and yellow, front lens)

### Community 179 - "Modules Before Render"
Cohesion: 0.50
Nodes (5): Screwed base panels with cutouts, Module mounting points (eight circled holes), Step 9 render: underside before modules are fitted, Speaker in enclosure side, Brass threaded inserts

### Community 180 - "Buck Converter Tray Render"
Cohesion: 0.40
Nodes (5): L-shaped corner brackets locating the board, P13 Buck Converter Tray (3D part render), Raised block with hole at one end of tray, Chamfered screw mounting tabs, Parallel support ribs on tray floor

### Community 181 - "Blower Bracket Part Render"
Cohesion: 0.40
Nodes (5): P16 Blower Bracket (CAD render), Raised corner boss with hole, Open forked cradle frame, Lipped side wall, Two-hole screw-down foot with gusseted stem

### Community 182 - "Schedule Clock Fields"
Cohesion: 0.40
Nodes (5): Clock, clock, enabled, inside, window

### Community 183 - "Sky Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 184 - "IR Save Screenshot"
Cohesion: 0.60
Nodes (5): Power and Input IR Keys, Profile Name Field (lower case and hyphens, names the built file), Shareable Projector Profile (projector_ir/profiles/), Replay Run Verification, projector_ir Save Screen (terminal UI screenshot)

### Community 185 - "Portal Old Credentials Test"
Cohesion: 0.40
Nodes (5): OldCreds, check, magic, pass, ssid

### Community 186 - "Sky Spike Job States"
Cohesion: 0.40
Nodes (5): St, Done, Failed, Idle, Reading

### Community 187 - "End Frames Figure"
Cohesion: 0.83
Nodes (4): End frame (trussed, flanged top and bottom), Assembly render: the two I-shaped end frames, Ringed hole positions (solid and dotted markers), Port end frame (trussed, with extra holes along lower flange)

### Community 188 - "Floor Plates Figure"
Cohesion: 0.83
Nodes (4): Assembly Figure I: Floor Plates (isometric render), Floor plate, Ring markers on holes (solid and dashed), Port floor plate

### Community 189 - "Top Plates Figure"
Cohesion: 1.00
Nodes (4): Assembly render: top plates with highlighted holes, Twelve highlighted holes across the top plates, Port top plate, Top plate

### Community 190 - "Blower Before Render"
Cohesion: 0.67
Nodes (4): Assembly render: s1 blower, before (truss frame with two insert positions circled), Highlighted blower mounting inserts (two, lower flange), Brass threaded inserts in frame flanges, Truss frame part with upper and lower flanges

### Community 191 - "Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor Plate Through Cutouts (two large round, chamfered windows, long slot, short rounded slot), P01 Floor Plate (enclosure part render), Floor Plate Raised Upright Tab, Floor Plate Small Round Holes

### Community 192 - "Port Floor Plate Part Render"
Cohesion: 0.50
Nodes (4): Floor plate chamfered cutouts (three small, one large), P02 Floor Plate (port) CAD render, Floor plate round through-holes along edges, Floor plate upright ribs (two raised tabs)

### Community 193 - "Rear Frame Render"
Cohesion: 0.50
Nodes (4): Central chamfered rectangular cutout, Elongated chamfered slots in rear plate, P07 Rear Frame (CAD render of enclosure part), Top and bottom flanges with three holes each

### Community 194 - "Light Sensor Plate Part Render"
Cohesion: 0.50
Nodes (4): Chamfered Square Plate Outline, Four Corner Mounting Holes (light sensor plate), P22 Light Sensor Plate (CAD render), Stepped Central Bore (light sensor plate)

### Community 195 - "Sky Job Kinds"
Cohesion: 0.50
Nodes (4): Job, Location, None, Weather

### Community 196 - "Release Script"
Cohesion: 0.67
Nodes (3): PYTHONDONTWRITEBYTECODE, release.sh script, usage()

### Community 197 - "Sky Spike Job Kinds"
Cohesion: 0.50
Nodes (4): Job, Location, None, Weather

### Community 198 - "Captive Portal Sign-in Screenshot"
Cohesion: 0.67
Nodes (3): Phone screenshot: Android 'Sign in to Wi-Fi network' notification for komorebi, Captive portal sign-in notification (Android System), komorebi Wi-Fi hotspot

### Community 199 - "Buck Clamp Bar Render"
Cohesion: 0.67
Nodes (3): P14 Buck Converter Clamp Bar (part render), Clamp Bar End Tab, Clamp Bar Screw Pad with Through Hole

## Ambiguous Edges - Review These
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
- `01 Cage floor plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `03 Cage top plate (print sheet)` → `09 Cage seam strap x2 (print sheet)`  [AMBIGUOUS]
  enclosure/3d-printing/09 Cage seam strap x2.pdf · relation: conceptually_related_to
- `Dashed-ringed positions on the smaller floor piece` → `Solid-ringed insert positions flanking the seam`  [AMBIGUOUS]
  enclosure/assets/assembly/s2-floor-before.png · relation: conceptually_related_to
- `Raspberry Pi Pico board (mounted)` → `Screw heads on plate face`  [AMBIGUOUS]
  enclosure/assets/assembly/s1-pico-after.png · relation: conceptually_related_to
- `Clear domed LED (likely IR emitter)` → `Small board with resistors R1, R2, R3`  [AMBIGUOUS]
  enclosure/assets/cage-13-ir-holder-inside.png · relation: shares_data_with
- `Quick Kit 2024 editions, incl. Quick Kit Mini (Doscher, 2023)` → `Principle 7: Air gaps (nothing sits in front of a vent)`  [AMBIGUOUS]
  enclosure/DESIGN_LANGUAGE.md · relation: cites
- `Speaker partly visible at the lower edge` → `Enclosure cage CAD render, top view (cage-04-top)`  [AMBIGUOUS]
  enclosure/assets/cage-04-top.png · relation: references
- `Side-mounted round speaker driver` → `Yellow block behind the speaker (possibly speaker housing or battery)`  [AMBIGUOUS]
  enclosure/assets/assembly/hero.png · relation: conceptually_related_to
- `DC Barrel Jack on Rear Panel` → `Lever Terminal Block (blue and red levers)`  [AMBIGUOUS]
  enclosure/assets/assembly/s6-terminal-exploded.png · relation: shares_data_with

## Knowledge Gaps
- **645 isolated node(s):** `azimuth_deg`, `elevation_deg`, `cc`, `lat`, `lon` (+640 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 961 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **20 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Building the cage (ASSEMBLY.md build guide)` connect `Cage Assembly Steps and Parts` to `Front Grill Exploded View`, `Cage Review and Work Steps`, `Rear Assembly Render`, `Controls Fitted Render`, `Pico Exploded View`, `Projector Exploded View`, `Port End Before Render`, `Buck Converter Exploded View`, `Wago Before Render`, `Underside Modules Exploded View`, `Print Profiles and Plates`, `Fusion Scripts and Fastener Placement`, `Floor Before Render`, `Port End Fitted Render`, `Port End Exploded View`, `Top Before Render`, `Grill Fitted Render`, `Underside Modules Fitted Render`, `Top Plate Part Render`, `Printed Holders Figure`, `Blower Fitted Render`, `Pico Fitted Render`, `Pico Before Render`, `Floor Fitted Render`, `Frames Before Render`, `Grill Before Render`, `Modules Before Render`, `Buck Converter Tray Render`, `Blower Bracket Part Render`, `End Frames Figure`, `Floor Plates Figure`, `Top Plates Figure`, `Blower Before Render`, `Floor Plate Part Render`, `Port Floor Plate Part Render`, `Rear Frame Render`, `Light Sensor Plate Part Render`, `Buck Clamp Bar Render`, `Port Bay Assembly Steps`, `Seams, Straps and Print Files`, `Buck Converter Fitted`, `Cage Frames and Supports Notes`, `Modules Assembly Step`, `Enclosure Rules and Workflow`, `Assembly Hero Render`, `Controls Exploded View`, `Frames Exploded View`, `Terminal Block Exploded View`, `Blower and Port End Frame Steps`, `Bench Assembly Steps`, `Blower Exploded View`, `Frames Fitted Render`, `Buck Cradle Before Render`, `Wago Exploded View`, `Top Plates Exploded View`, `Front Grill and Design Log`, `Floor Exploded View`, `Projector Fitted Render`, `Projector Bay Before Render`, `Terminal Splitter Render`, `Terminal Bay Before Render`, `Wago Fitted Render`, `Top Fitted Render`?**
  _High betweenness centrality (0.226) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `EditScreen` (e.g. with `ReplayScreen` and `Sequence`) actually correct?**
  _`EditScreen` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `azimuth_deg`, `elevation_deg`, `cc` to the rest of the system?**
  _645 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Guide Shot Builder` be split into smaller, more focused modules?**
  _Cohesion score 0.06646825396825397 - nodes in this community are weakly interconnected._
- **Why does `Enclosure README (index of the printed open cage)` connect `Print Profiles and Plates` to `Guide Shot Builder`, `Cage Assembly Steps and Parts`, `Enclosure Design Language`, `Cage CAD Builder`, `Annotation Sheet Drawing`, `Enclosure Rules and Workflow`, `Fusion Scripts and Fastener Placement`?**
  _High betweenness centrality (0.155) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Green circuit board behind front slot (appears to be a Pi Pico)` and `Round panel socket (possibly DC barrel jack)`?**
  _Edge tagged AMBIGUOUS (relation: conceptually_related_to) - confidence is low._
- **What is the exact relationship between `Rear panel jack and round fitting with solder lugs` and `Grey inline Wago-style splitter block with blue and red levers`?**
  _Edge tagged AMBIGUOUS (relation: shares_data_with) - confidence is low._