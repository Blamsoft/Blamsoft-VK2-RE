# Copyright 2017 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;

# Parse gui
my $gui_lua = "./GUI/Output/gui.lua";
my @gui = ();
open (MYFILE, $gui_lua);
while (<MYFILE>) {
	chomp;
	push @gui, $_;
}
close MYFILE;

my %dimensions = ();
my $cur_property = "";
my $height_found = false;
my $width_found = false;
foreach my $line (@gui) {
	if ($line =~ /gesture_function = "recognize_gesture_(\w+)"/) {
		$cur_property = $1;
		$height_found = false;
		$width_found = false;
	}
	if ($line =~ /height = (\d+)/ and !$height_found) {
		$dimensions{$cur_property}{height} = $1;
		$height_found = true;
	}
	if ($line =~ /width = (\d+)/ and !$width_found) {
		$dimensions{$cur_property}{width} = $1;
		$width_found = true;
	}
}

# Parse hdgui
my $hdgui_orig_lua = "./hdgui_orig.lua";
my @hdgui_orig = ();
my @hdgui = ();
my @display = ();

open (MYFILE, $hdgui_orig_lua);
while (<MYFILE>) {
	chomp;
	push @hdgui_orig, $_;
}
close MYFILE;

my $scope = 0;
my $replace = false;
my $property = "";
my $default = 0;
my $main_node = "";
my $ui_name = "";
my $common = false;
my $stereo = "";
my @ui_selector_text = ();

foreach my $line (@hdgui_orig) {
	if ($scope eq 2) {
		if ($line =~ /jbox\.(\w*)/) {
			if ($1 eq "popup_button") {
				unless ($line =~ /keep/) {
					$replace = true;
					push @hdgui, "		--jbox.number{";
				}
				if ($line =~ /common/) {
					$common = true;
				}
				if ($line =~ /stereo/) {
					$stereo = "_stereo";
				}
				@ui_selector_text = ();
			}
		}
	}
	if ($replace) {
		if ($line =~ /value = \"(.*)\"/) {
			$property = $1;
			$line =~ s/^\s+//;
			push @hdgui, "			-- $line";
		}
		elsif ($line =~ /name/ or $line =~ /default/ or $line =~ /selector/ or $line =~ /max/ or $line =~ /min/ or $line =~ /stepped/) {
			push @hdgui, $line;
			if ($line =~ /-- ui_name = \"(.*)\"/) {
				$ui_name = $1;
			}
			if ($line =~ /-- ui_selector_text = \"(.*)\"/) {
				push @ui_selector_text, $1;
			}
			if ($line =~ /-- default = (\d+)/) {
				$default = $1;
			}
		}
		elsif ($line =~ /main_node=\"(.*)\"/) {
			$main_node = $1;
		}
	}
	else {
		push @hdgui, $line;
	}
	my @characters = split(//, $line);
	foreach my $char (@characters) {
		if ($char eq "{") {
			$scope++;
		}
		elsif ($char eq "}") {
			$scope--;
			if ($scope eq 2) {
				if ($replace) {
					# hdgui
					push @hdgui, "		--},";
					#push @hdgui, '		jbox.static_decoration{';
        			#push @hdgui, '			graphics={';
					#push @hdgui, "				main_node = \"$main_node/Display/Display/Glass\"";
					#push @hdgui, '			},';
					#push @hdgui, '			blend_mode="normal"';
	    			#push @hdgui, '		},';
					$property =~ /\/(\w+)$/;
					my $property_name = $1;
					print "$property_name\n";
					push @hdgui, '		jbox.custom_display{';
					push @hdgui, '			graphics={';
					push @hdgui, "				main_node = \"$main_node/Display/Display/Pixels\"";
					push @hdgui, '			},';
					push @hdgui, "			display_width_pixels = $dimensions{$property_name}{width},";
					push @hdgui, "			display_height_pixels = $dimensions{$property_name}{height},";
					if ($common) {
						push @hdgui, "			draw_function=\"display_vk2_popup_button$stereo\",";
					}
					else {
						push @hdgui, "			draw_function=\"display_$property_name\",";
					}
					push @hdgui, "			gesture_function=\"recognize_gesture_$property_name\",";
					push @hdgui, '			values={';
					push @hdgui, "				\"$property\",";
					push @hdgui, '			},';
					push @hdgui, "			-- ui_text = \"Change $ui_name\"";
        			push @hdgui, '		},';

					#display
					$main_node =~ s/\//_/g;
					$main_node =~ s/_root_gui_//;
					my $code;
					$code = <<"END_CODE";
function display_${property_name}(property_values, display_properties, dirty_rect)
    local width = display_properties.width
	local height = display_properties.height
	local top = 0
	if (height == 14) then top = 0.5 end
	jbox_display.draw_text({left=2, top=top, right=width, bottom=height}, "center", ${property_name}_name(property_values[1]), "Small LCD font", red)
end
END_CODE
					unless ($common) {
						push @display, $code;
					}
					
					my $items = "${property_name}_items";
					if ($common) {
						$items = "vk2_popup_button_items$stereo";
					}
					if ($common) {
						$code = <<"END_CODE";
function recognize_gesture_${property_name}(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "${property_name}_reset",
			}
		}
		return gesture_definition
	end
	if (gesture_start_point.modifier_key1) then
		return recognize_gesture_$main_node\_drag(property_values, display_properties, gesture_start_point)
	end
	local source_select = property_values[1]
	if (source_select > 53) then -- Audio Inputs
		source_select = source_select + 7
	elseif (source_select > 47) then -- CV Inputs
		source_select = source_select + 6
	elseif (source_select > 34) then -- LFO 2
		source_select = source_select + 5
	elseif (source_select > 27) then -- LFO 1
		source_select = source_select + 4
	elseif (source_select > 17) then -- Oscillator 3
		source_select = source_select + 3
	elseif (source_select > 12) then -- Oscillator 2
		source_select = source_select + 2
	elseif (source_select > 7) then -- Oscillator 1
		source_select = source_select + 1
	end
	local my_items = ${items}(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "${property_name}_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end
END_CODE
					}
					else {
						$code = <<"END_CODE";
function recognize_gesture_${property_name}(property_values, display_properties, gesture_start_point)
    if (gesture_start_point.modifier_key2 or gesture_start_point.modifier_key3) then
		local gesture_definition = {
			custom_data = {
			},
			handlers = {
				on_tap = "${property_name}_reset",
			}
		}
		return gesture_definition
	end
	local source_select = property_values[1]
	local my_items = ${items}(source_select)
	local gesture_definition = {
		popup_def = {on_menu = "${property_name}_menu_clicked", selected=source_select, items=my_items},
		custom_data = {
		},
	}
    return gesture_definition
end
END_CODE
					}
					push @display, $code;
					
					if ($common) {
						$code = <<"END_CODE";
function ${property_name}_menu_clicked(property_values, index, custom_data)
    local changes = {}
	if (index > 60) then -- Audio Inputs
		index = index - 7
	elseif (index > 53) then -- CV Inputs
		index = index - 6
	elseif (index > 39) then -- LFO 2
		index = index - 5
	elseif (index > 31) then -- LFO 1
		index = index - 4
	elseif (index > 20) then -- Oscillator 3
		index = index - 3
	elseif (index > 14) then -- Oscillator 2
		index = index - 2
	elseif (index > 8) then -- Oscillator 1
		index = index - 1
	end
    changes[1] = index
    local undo_string = string.format("Change $ui_name")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end
END_CODE
					}
					else {
						$code = <<"END_CODE";
function ${property_name}_menu_clicked(property_values, index, custom_data)
    local changes = {}
    changes[1] = index
    local undo_string = string.format("Change $ui_name")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end
END_CODE
					}
					push @display, $code;

					$code = <<"END_CODE";
function ${property_name}_reset(property_values, display_properties, gesture_info, custom_data)
    local changes = {}
	if (gesture_info.start_point.modifier_key2) then
		changes[1] = $default
	elseif (gesture_info.start_point.modifier_key3) then
    	changes[1] = 0
	end

    local undo_string = string.format("Change $ui_name")
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end
END_CODE
					push @display, $code;

					unless ($common) {
						# name
						push @display, "function ${property_name}_name(selection)";
    					push @display, "    local i = 0";
						foreach my $text (@ui_selector_text) {
							push @display, "    if (selection == i) then return \"$text\" end i = i + 1";
						}
						push @display, "end";
						push @display, "";

						# items
						push @display, "function ${property_name}_items(source_select)";
						push @display, "    local my_items = {";
						my $i = 0;
						foreach my $text (@ui_selector_text) {
							$text =~ s/ In / Input /;
							push @display, "        {name=\"$text\", checked=source_select==$i},";
							$i++;
						}
						push @display, "    }";
						push @display, "    return my_items";
						push @display, "end";
						push @display, "";
					}

					if ($common) {
						# undo string
						push @display, "local $main_node\_undo_string = \"Change $ui_name\"";
						push @display, "";
					}

					$replace = false;
					$common = false;
					$stereo = "";
				}
			}
		}  
	}
}

# hdgui
my $hdgui_lua = "./GUI/resources/scripts/hdgui.lua";
open (MYFILE, ">$hdgui_lua");
foreach my $line (@hdgui) {
	print MYFILE $line."\n";
}
close MYFILE;

# display
my $display_lua = "./display.lua";
open (MYFILE, $display_lua);
my $header_done = false;
my $generated_section = false;
my @display_lua_header = ();
my @display_lua_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_HDGUI%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @display_lua_header, $line;
	}
	elsif (!$generated_section) {
		push @display_lua_footer, $line;
	}
	if ($line =~ /%GENERATE_HDGUI%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

open (MYFILE, ">$display_lua");
print MYFILE @display_lua_header;
foreach my $line (@display) {
	print MYFILE $line."\n";
}
print MYFILE @display_lua_footer;
close MYFILE;
