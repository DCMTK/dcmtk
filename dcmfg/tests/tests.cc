/*
 *
 *  Copyright (C) 2015-2026, Open Connections GmbH
 *  All rights reserved.  See COPYRIGHT file for details.
 *
 *  This software and supporting documentation were developed by
 *
 *    OFFIS e.V.
 *    R&D Division Health
 *    Escherweg 2
 *    D-26121 Oldenburg, Germany
 *
 *
 *  Module:  dcmfg
 *
 *  Author:  Michael Onken
 *
 *  Purpose: main test program
 *
 */

#include "dcmtk/config/osconfig.h"

#include "dcmtk/ofstd/oftest.h"

OFTEST_REGISTER(dcmfg_concatenation_creator);
OFTEST_REGISTER(dcmfg_concatenation_creator_fail);
OFTEST_REGISTER(dcmfg_concatenation_creator_short_pixdata);
OFTEST_REGISTER(dcmfg_concatenation_creator_1bit_partial_byte);
OFTEST_REGISTER(dcmfg_concatenation_creator_unsupported);
OFTEST_REGISTER(dcmfg_concatenation_creator_pixel_data_element);
OFTEST_REGISTER(dcmfg_concatenation_creator_input_handling);
OFTEST_REGISTER(dcmfg_concatenation_creator_many_frames);
OFTEST_REGISTER(dcmfg_concatenation_loader);
OFTEST_REGISTER(dcmfg_concatenation_loader_short_pixdata);

OFTEST_REGISTER(dcmfg_ct_image_frame_type);
OFTEST_REGISTER(dcmfg_ct_acquisition_type);
OFTEST_REGISTER(dcmfg_ct_acquisition_details);
OFTEST_REGISTER(dcmfg_ct_table_dynamics);
OFTEST_REGISTER(dcmfg_ct_position);
OFTEST_REGISTER(dcmfg_derivation_image);
OFTEST_REGISTER(dcmfg_derivation_image_compare);
OFTEST_REGISTER(dcmfg_fgbase_fgunknown);
OFTEST_REGISTER(dcmfg_frame_content);
OFTEST_REGISTER(dcmfg_framesorter_ipp);
OFTEST_REGISTER(dcmfg_irradiation_event_identification);
OFTEST_REGISTER(dcmfg_real_world_value_mapping_first_last_value_mapped);
OFTEST_REGISTER(dcmfg_stack_frames);
OFTEST_REGISTER(dcmfg_stackinterface_clear);
OFTEST_REGISTER(dcmfg_stackinterface_roundtrip);
OFTEST_REGISTER(dcmfg_stackinterface_check);

OFTEST_REGISTER(dcmfg_fginterface_add_get);
OFTEST_REGISTER(dcmfg_fginterface_shared);
OFTEST_REGISTER(dcmfg_fginterface_delete_perframe);
OFTEST_REGISTER(dcmfg_fginterface_delete_frame);
OFTEST_REGISTER(dcmfg_fginterface_out_of_order_insert);
OFTEST_REGISTER(dcmfg_fginterface_replace_perframe);
OFTEST_REGISTER(dcmfg_fginterface_write_read_roundtrip);
OFTEST_REGISTER(dcmfg_fginterface_clear);
OFTEST_REGISTER(dcmfg_fginterface_convert_shared_to_perframe);
OFTEST_REGISTER(dcmfg_fginterface_write_1based_frames);
OFTEST_REGISTER(dcmfg_fginterface_write_parallel_gaps);
OFTEST_REGISTER(dcmfg_fginterface_pixel_value_transformation);
OFTEST_REGISTER(dcmfg_ct_image_frame_type_five_values);
OFTEST_REGISTER(dcmfg_ct_xray_details);
OFTEST_REGISTER(dcmfg_ct_additional_xray_source);
OFTEST_REGISTER(dcmfg_irradiation_event_identification_multiple);
OFTEST_REGISTER(dcmfg_fginterface_image_data_type);
OFTEST_REGISTER(dcmfg_fginterface_read_parallel_sop_class);
OFTEST_REGISTER(dcmfg_real_world_value_mapping_implicit_vr);
OFTEST_REGISTER(dcmfg_real_world_value_mapping_compare);

OFTEST_MAIN("dcmfg")
