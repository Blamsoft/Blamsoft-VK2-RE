# Copyright 2017 Blamsoft, Inc.

use strict;
use warnings;
use Cwd;
use constant true => 1;
use constant false => 0;
use XML::LibXML;
use Data::Dumper;

my $display_lua = "./display.lua";

if (-e $display_lua and  (stat($0))[9] <= (stat($display_lua))[9]) {
	print "Lua up to date\n";
	#exit 0;
}

print "Generating...\n";

my $space4 = "    ";
my $space8 = "        ";
my $space12 = "            ";
my $space16 = "                ";

############################################### routing.cpp

open (MYFILE, $display_lua);
my $header_done = false;
my $generated_section = false;
my @display_lua_header = ();
my @display_lua_footer = ();
foreach my $line (<MYFILE>) {
	if ($line =~ /%END_GENERATE_DRAG%/) {
		$generated_section = false;
	}
	if (!$header_done) {
		push @display_lua_header, $line;
	}
	elsif (!$generated_section) {
		push @display_lua_footer, $line;
	}
	if ($line =~ /%GENERATE_DRAG%/) {
		$header_done = true;
		$generated_section = true;
	}
}
close MYFILE;

my @display_lua_generated = ();

push @display_lua_generated, "-- Drag to source";

my $file = './GUI/resources/scenegraphs/front.sg';
my $parser = XML::LibXML->new();
my $doc = $parser->parse_file($file);

my $x_pixel_ratio = 754/482.6;
my $y_pixel_ratio = 69/44.45;
my $x = 0;
my $y = 0;
my $id = "";
my %knobs = ();
my %displays = ();
sub traverse {
	my $root = shift;
	my $translation_x = 0;
	my $translation_y = 0;
	my $id_restore = $id;
	foreach my $node ($root->childNodes()) {
		if ($node->nodeName eq 'translation') {
    		my $distance = $node->getAttribute('distance');
			$distance =~ /([-+]?[0-9]*\.?[0-9]+) ([-+]?[0-9]*\.?[0-9]+) ([-+]?[0-9]*\.?[0-9]+)/;
			$translation_x = $1;
			$translation_y = $2;
			$x = $x + $translation_x;
			$y = $y + $translation_y;
		}
		if ($node->nodeName eq 'translationNode') {
    		my $sub_id = $node->getAttribute('id');
			if ($id_restore eq "") {
				$id = $sub_id;
			}
			else {
				$id = $id_restore . "_" . $sub_id;
			}
		}
		if ($node->nodeName eq 'scenegraph') {
    		my $file = $node->getAttribute('file');
			my $real_x = $x_pixel_ratio*$x;
			my $real_y = $y_pixel_ratio*$y;
			if ($file =~ /Knob.*sg/ 
			 or $file =~ /Wheel/ 
			 or $file =~ /Routing_Display/) {
				$id =~ s/root_gui_//;
				my $match = false;
				my $wheel = false;
				my $smallest_knob = false;
				my $largest_knob = false;
				my $table_complete = false;

				# push @sources, "Off";
				# push @sources, "Note";
				# push @sources, "Velocity";
				# push @sources, "A. Touch";
				# push @sources, "M. Wheel";
				if ($id eq "Performance_Mod_Wheel") {
					$id = "M. Wheel";
					$match = true;
					$wheel = true;
				}
				# push @sources, "P. Wheel";
				if ($id eq "Performance_Pitch_Wheel") {
					$id = "P. Wheel";
					$match = true;
					$wheel = true;
				}
				# push @sources, "Constant";
				# push @sources, "Random";
				# push @sources, "OSC1 Sine";
				# push @sources, "OSC1 Tri";
				# push @sources, "OSC1 Saw";
				# push @sources, "OSC1 Rect";
				# push @sources, "OSC1 VK-1";
				if ($id eq "Oscillator_1_Fine") {

					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC1 Sine"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC1 Tri"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC1 Saw"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC1 Rect"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC1 VK-1"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "OSC2 Sine";
				# push @sources, "OSC2 Tri";
				# push @sources, "OSC2 Saw";
				# push @sources, "OSC2 Rect";
				# push @sources, "OSC2 VK-1";
				if ($id eq "Oscillator_2_Fine") {

					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC2 Sine"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC2 Tri"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC2 Saw"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC2 Rect"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC2 VK-1"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "OSC3 Sine";
				# push @sources, "OSC3 Tri";
				# push @sources, "OSC3 Saw";
				# push @sources, "OSC3 Rect";
				# push @sources, "OSC3 VK-1";
				if ($id eq "Oscillator_3_Fine") {

					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC3 Sine"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y+60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC3 Tri"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC3 Saw"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-60;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC3 Rect"}}, $table;

					$table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -5+$real_y-120;
					$table->{'width'} = 80;
					$table->{'height'} = 60;
					push @{$knobs{"OSC3 VK-1"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "Mixer";
				if ($id eq "Mixer_Mix_3_Amount") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -35+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 460;
					push @{$knobs{"Mixer"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "Filters";
				if ($id eq "Filters_Resonance") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -15+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 300;
					push @{$knobs{"Filters"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "Amp";
				if ($id eq "Amplifier_Level") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = -50+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 220;
					push @{$knobs{"Amp"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "P. Noise";
				# push @sources, "W. Noise";
				# push @sources, "LFO1 Sine";
				# push @sources, "LFO1 Tri";
				# push @sources, "LFO1 Ramp";
				# push @sources, "LFO1 Saw";
				# push @sources, "LFO1 Sqr";
				# push @sources, "LFO1 SH 1";
				# push @sources, "LFO1 SH 2";
				if ($id eq "LFOs_Rate_1") {

					my $table = {};
					$table->{'x'} = 50+$real_x-60;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 Sine"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x-40;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 Tri"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x-20;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 Ramp"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 Saw"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+20;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 Sqr"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+40;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 SH 1"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+60;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO1 SH 2"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "LFO2 Sine";
				# push @sources, "LFO2 Tri";
				# push @sources, "LFO2 Ramp";
				# push @sources, "LFO2 Saw";
				# push @sources, "LFO2 Sqr";
				# push @sources, "LFO2 SH 1";
				# push @sources, "LFO2 SH 2";
				if ($id eq "LFOs_Rate_2") {

					my $table = {};
					$table->{'x'} = 50+$real_x-60;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 Sine"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x-40;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 Tri"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x-20;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 Ramp"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 Saw"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+20;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 Sqr"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+40;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 SH 1"}}, $table;

					$table = {};
					$table->{'x'} = 50+$real_x+60;
					$table->{'y'} = $real_y;
					$table->{'width'} = 20;
					$table->{'height'} = 40;
					push @{$knobs{"LFO2 SH 2"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "EG 1";
				if ($id eq "Envelope_1_Sustain") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = 20+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 330;
					push @{$knobs{"EG 1"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "EG 2";
				if ($id eq "Envelope_2_Sustain") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = 20+$real_y;
					$table->{'width'} = 80;
					$table->{'height'} = 330;
					push @{$knobs{"EG 2"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "Mod Bus 1";
				if ($id eq "Modulation_Buses_Scale_1_Amount") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = $real_y;
					$table->{'width'} = 170;
					$table->{'height'} = 50;
					push @{$knobs{"Mod Bus 1"}}, $table;

					#$table = {};
					#$table->{'x'} = $real_x+42.5;
					#$table->{'y'} = $real_y;
					#$table->{'width'} = 85;
					#$table->{'height'} = 50;
					#push @{$knobs{"Mod Bus 1*MW"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "Mod Bus 2";
				if ($id eq "Modulation_Buses_Scale_2_Amount") {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = $real_y;
					$table->{'width'} = 170;
					$table->{'height'} = 50;
					push @{$knobs{"Mod Bus 2"}}, $table;

					#$table = {};
					#$table->{'x'} = $real_x+42.5;
					#$table->{'y'} = $real_y;
					#$table->{'width'} = 85;
					#$table->{'height'} = 50;
					#push @{$knobs{"Mod Bus 2*MW"}}, $table;

					$table_complete = true;
					$match = true;
				}
				# push @sources, "CV In 1";
				# push @sources, "CV In 2";
				# push @sources, "CV In 3";
				# push @sources, "CV In 4";
				# push @sources, "CV In 5";
				# push @sources, "CV In 6";
				# push @sources, "Audio In 1";
				# push @sources, "Audio In 2";
				# push @sources, "Audio In 3";
				# push @sources, "Audio In 4";
				# push @sources, "Audio In 5";
				# push @sources, "Audio In 6";
			
				if ($match == true) {
    				print "    $id: $real_x, $real_y\n";
				}
				else {
					print "$id: $real_x, $real_y\n";
				}
				unless ($table_complete) {
					my $table = {};
					$table->{'x'} = $real_x;
					$table->{'y'} = $real_y;
					if ($smallest_knob) {
						$table->{'width'} = 15;
						$table->{'height'} = 15;
					}
					if ($wheel) {
						$table->{'width'} = 20;
						$table->{'height'} = 60;
					}
					if ($largest_knob) {
						$table->{'width'} = 30;
						$table->{'height'} = 30;
					}
					push @{$knobs{$id}}, $table;
				}
			}
			if ($file =~ /Display_24\.sg/) {
				$id =~ s/root_gui_//;
    			#print "$id: $real_x, $real_y\n";
				$displays{$id}{'x'} = $real_x;
				$displays{$id}{'y'} = $real_y;
			}
		}
		traverse($node);		
	}
	$id = $id_restore;
	$x = $x - $translation_x;
	$y = $y - $translation_y;
}

traverse($doc->documentElement());

my @sources = ();
push @sources, "Off";
push @sources, "Note";
push @sources, "Velocity";
push @sources, "A. Touch";
push @sources, "M. Wheel";
push @sources, "P. Wheel";
push @sources, "Constant";
push @sources, "Random";
push @sources, "OSC1 Sine";
push @sources, "OSC1 Tri";
push @sources, "OSC1 Saw";
push @sources, "OSC1 Rect";
push @sources, "OSC1 VK-1";
push @sources, "OSC2 Sine";
push @sources, "OSC2 Tri";
push @sources, "OSC2 Saw";
push @sources, "OSC2 Rect";
push @sources, "OSC2 VK-1";
push @sources, "OSC3 Sine";
push @sources, "OSC3 Tri";
push @sources, "OSC3 Saw";
push @sources, "OSC3 Rect";
push @sources, "OSC3 VK-1";
push @sources, "Mixer";
push @sources, "Filters";
push @sources, "Amp";
push @sources, "P. Noise";
push @sources, "W. Noise";
push @sources, "LFO1 Sine";
push @sources, "LFO1 Tri";
push @sources, "LFO1 Ramp";
push @sources, "LFO1 Saw";
push @sources, "LFO1 Sqr";
push @sources, "LFO1 SH 1";
push @sources, "LFO1 SH 2";
push @sources, "LFO2 Sine";
push @sources, "LFO2 Tri";
push @sources, "LFO2 Ramp";
push @sources, "LFO2 Saw";
push @sources, "LFO2 Sqr";
push @sources, "LFO2 SH 1";
push @sources, "LFO2 SH 2";
push @sources, "EG 1";
push @sources, "EG 2";
push @sources, "Mod Bus 1";
push @sources, "Mod Bus 1*MW";
push @sources, "Mod Bus 2";
push @sources, "Mod Bus 2*MW";
push @sources, "CV In 1";
push @sources, "CV In 2";
push @sources, "CV In 3";
push @sources, "CV In 4";
push @sources, "CV In 5";
push @sources, "CV In 6";
push @sources, "Audio In 1";
push @sources, "Audio In 2";
push @sources, "Audio In 3";
push @sources, "Audio In 4";
push @sources, "Audio In 5";
push @sources, "Audio In 6";

print "Generating...\n";
my @display_keys = sort keys %displays;
for my $display (@display_keys) {
	my $i = 0;
	my $code = <<"END_CODE";

function recognize_gesture_$display\_drag(property_values, display_properties, gesture_start_point)
    local gesture_definition = {
        custom_data = {
        },
        handlers = {
            on_update = "update_$display\_drag",
        }
    }
    return gesture_definition
end

function update_$display\_drag(property_values, display_properties, gesture_info, custom_data)
	local new_x = gesture_info.current_point.x + $displays{$display}{'x'} - 47/2
    local new_y = gesture_info.current_point.y - $displays{$display}{'y'} - 14/2
    local source = 0
END_CODE
	push @display_lua_generated, $code;
	for my $source (@sources) {
		if ($knobs{$source}) {
			for my $coordinates (@{$knobs{$source}}) {
				my $width = 20;
				my $height = 20;
				if ($coordinates->{'width'}) {
					$width = $coordinates->{'width'};
					$height = $coordinates->{'height'};
				}
				#print "$source: $i\n";
				$code = <<"END_CODE";
	if (new_x-$width/2 < $coordinates->{'x'} and new_x+$width/2 > $coordinates->{'x'}) then
        if (new_y-$height/2 < 0 - $coordinates->{'y'} and new_y+$height/2 > 0 - $coordinates->{'y'}) then
			-- $source
            source = $i
        end
    end
END_CODE
				push @display_lua_generated, $code;
			}
		}
		$i++;
	}
	$code = <<"END_CODE";
	local changes = {}
	changes[1] = source
    local undo_string = $display\_undo_string;
	return { gesture_ui_name = jbox.ui_text(undo_string), property_changes = changes }
end
END_CODE
	push @display_lua_generated, $code;
}

#print Dumper(%knobs);
#print Dumper(%displays);

open (MYFILE, ">$display_lua");
print MYFILE @display_lua_header;
foreach my $line (@display_lua_generated) {
	print MYFILE $line."\n";
}
print MYFILE @display_lua_footer;
close MYFILE;
