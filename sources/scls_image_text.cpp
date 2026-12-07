//******************
//
// scls_image_text.cpp
//
//******************
// Presentation :
//
// SCLS is a project containing base functions for C++.
// It can also be use in any projects.
//
// The Image "Michelangelo" part represents a lot of usefull datas manipulation for images.
// It is named after one of the greatest painter of all time, Michelangelo.
//
// This file contains the source code of scls_image_text.h.
//
//******************
//
// License (LGPL V3.0) :
//
// Copyright (C) 2024 by Aster System, Inc. <https://aster-system.github.io/aster-system/>
// This file is part of SCLS.
// SCLS is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
// SCLS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with SCLS. If not, see <https://www.gnu.org/licenses/>.
//

// Include the good header file
#include <charconv>
#include "../scls_image.h"

// The namespace "scls" is used to simplify the all.
namespace scls {
    // List of all the fonts in the system
	std::map<std::string, Font> __system_fonts = std::map<std::string, Font>();

	// Returns if a certain system font is stored in the program or not
    bool contains_system_font(std::string font) {
        // Assert
        if(__system_fonts.size() <= 0){load_system_font();}

        for(std::map<std::string, Font>::iterator it = __system_fonts.begin();it!=__system_fonts.end();it++) {if(it->first == font) return true;}
        return false;
    };

    // Load all the fonts system fonts
    void load_system_font() {
        __system_fonts.clear();
        std::vector<std::string> font_files = std::vector<std::string>();
        std::vector<std::string> subpaths = directory_content(BASE_FONT_PATH, true);

        for(int i = 0;i<static_cast<int>(subpaths.size());i++){if(file_extension(subpaths[i]) == "ttf"){font_files.push_back(subpaths[i]);}}

        for(int i = 0;i<static_cast<int>(font_files.size());i++) {
            Font font; font.font_path = font_files[i];
            std::string font_name = "";
            std::string font_full_name = file_name(font_files[i]);
            std::vector<std::string> cutted = cut_string(font_full_name, "-");
            std::string last_name = "";
            if(cutted.size() > 0) {
                std::string descriptor = cutted[cutted.size() - 1];
                if(contains_string(descriptor, "Bold"))
                {
                    font.bold = true;
                    last_name += "b";
                }
                if(contains_string(descriptor, "Italic"))
                {
                    font.italic = true;
                    last_name += "i";
                }
                if(contains_string(descriptor, "Condensed"))
                {
                    font.condensed = true;
                    last_name += "c";
                }
                if(contains_string(descriptor, "Light"))
                {
                    font.light = true;
                    last_name += "l";
                }
                font.font_family = cutted[0];
                font_name = cutted[0];
            }
            __system_fonts[font_name + last_name] = font;
        }
	};

	// Return the system path of a font
    Font get_system_font(std::string font, bool bold, bool italic, bool condensed, bool light) {
	    if(__system_fonts.size() <= 0){load_system_font();}

	    std::string last_name = "";
	    if(bold) last_name += "b";
	    if(italic) last_name += "i";
	    if(condensed) last_name += "c";
	    if(light) last_name += "l";

	    if(!contains_system_font(font + last_name)) {
            print("Error", "SCLS Image Michelangelo", "The \"" + font + last_name + "\" system font you want to get does not exist.");
            return __system_fonts[__default_font];
	    }

        return __system_fonts[font + last_name];
	};
	Font get_system_font(){return get_system_font(__default_font, false, false, false, false);}

	// Print each system fonts
    void print_system_fonts() {
	    if(__system_fonts.size() <= 0) load_system_font();

	    for(std::map<std::string, Font>::iterator it = __system_fonts.begin();it!=__system_fonts.end();it++)
        {
            std::string message = "System font \"" + it->second.font_family + "\"";
            if(it->second.bold) message += " bold";
            if(it->second.condensed) message += " condensed";
            if(it->second.italic) message += " italic";
            if(it->second.light) message += " light";
            message += ".";
            std::string command_parameter = "\"" + it->second.font_family + "\"";
            if(it->second.bold) { command_parameter += ", true"; if(it->second.italic || it->second.condensed || it->second.light) command_parameter += ", "; }
            else if(it->second.italic || it->second.condensed || it->second.light) command_parameter += ", false, ";
            if(it->second.italic) { command_parameter += "true"; if(it->second.condensed || it->second.light) command_parameter += ", "; }
            else if(it->second.condensed || it->second.light) command_parameter += "false, ";
            if(it->second.condensed) {command_parameter += "true"; if(it->second.light) command_parameter += ", "; }
            else if(it->second.light) command_parameter += "false, ";
            if(it->second.light) command_parameter += "true";
            message += " Use \"scls::get_system_font(" + command_parameter + ")\" to get it.";
            print("Information", "SCLS Fonts", message);
        }
	};

	// Text_Environment constructor
	Text_Environment::Text_Environment():Math_Environment(){}

	// Returns a color value
    scls::Color Text_Environment::value_color(std::string base)const{
        // Function
        scls::Function_Called_Text called_function = scls::parse_function_call(base);
        if(called_function.name == std::string("random")){return scls::Color(scls::random_int_between_included(0, 255), scls::random_int_between_included(0, 255), scls::random_int_between_included(0, 255));}
        else if(called_function.error != SCLS_FUNCTION_CALLED_TEXT_NOT_FUNCTION){scls::print("Warning", "SCLS Image", "Unknown \"" + called_function.name + "\" to parse color.");return scls::Color(0,0,0);}

        // Set the color
        std::vector<std::string> cutted = scls::Color::from_std_string_parts(base);

        // Get the color
        scls::Color to_return(255, 255, 255);
        if(cutted.size() > 1) {
            for(int i = 0;i<static_cast<int>(cutted.size());i++) {
                if(i == 0) to_return.set_red(scls::normalize_value(value_double(cutted[i]), 0, 255));
                else if(i == 1) to_return.set_green(scls::normalize_value(value_double(cutted[i]), 0, 255));
                else if(i == 2) to_return.set_blue(scls::normalize_value(value_double(cutted[i]), 0, 255));
                else if(i == 3) to_return.set_alpha(scls::normalize_value(value_double(cutted[i]), 0, 255));
            }
        }
        else if(cutted.size() == 1) {scls::defined_color_by_name(cutted.at(0), to_return);}

        return to_return;
    }
    // Returns a list color value
    std::vector<scls::Color> Text_Environment::value_color_list(std::string base)const{
        std::vector<std::string> cutted = scls::cut_string_out_of_2(base, std::string(","), std::string("("), std::string(")"));
        std::vector<scls::Color> to_return = std::vector<scls::Color>(cutted.size());
        for(int i = 0;i<static_cast<int>(cutted.size());i++){to_return[i] = value_color(cutted.at(i));}
        return to_return;
    }

    //*********
	//
	// Text creation
	//
	//*********

	// Hiddens variables
    FT_Library  _freetype_library;
    bool _free_type_library_inited = false;

    // Return the width of a char
    unsigned short _char_width(char character, FT_Face& face) {
        // Configure and load the FreeType glyph system
        FT_UInt index = FT_Get_Char_Index(face, (static_cast<unsigned char>(character)));
        //FT_Error error =
        FT_Load_Glyph(face, index, FT_LOAD_NO_BITMAP);
        FT_GlyphSlot binary_datas = face->glyph;
        //error =
        FT_Render_Glyph(binary_datas, FT_RENDER_MODE_NORMAL);

        return static_cast<unsigned short>(binary_datas->bitmap.width);
    };

    // Return a pointer to an image with a char on it
    __Image_Base* _char_image(unsigned int character, FT_Face& face, int& cursor_pos, unsigned int& real_width, int& y_pos, Color color) {
        // Configure and load the FreeType glyph system
        FT_UInt index = FT_Get_Char_Index(face, character);
        //FT_Error error =
        FT_Load_Glyph(face, index, 0);
        FT_GlyphSlot binary_datas = face->glyph;
        //error =
        FT_Render_Glyph(binary_datas, FT_RENDER_MODE_NORMAL);

        // Create and draw the image
        unsigned short height = static_cast<unsigned short>(binary_datas->bitmap.rows);
        unsigned short width = static_cast<unsigned short>(binary_datas->bitmap.width);
        __Image_Base* img = new __Image_Base();
        img->_load_from_text_binary(reinterpret_cast<char*>(binary_datas->bitmap.buffer), width, height, color.red(), color.green(), color.blue(), color.alpha());

        // Get the position of the cursor
        cursor_pos = binary_datas->bitmap_left;
        real_width = static_cast<unsigned int>(static_cast<double>(binary_datas->advance.x) / 64.0);
        y_pos = binary_datas->bitmap_top - height;

        return img;
    };

    //*********
	//
	// Hidden classes to handle text
	//
	//*********

	// Merges a style with this style
    void __Text_Style_Base::merge_style(__Text_Style_Base* to_merge){
        if(to_merge->a_alignment_horizontal){set_alignment_horizontal(to_merge->a_alignment_horizontal);}
        if(to_merge->a_background_color_modified){set_background_color(to_merge->a_background_color);}
        if(to_merge->a_border_bottom_width_modified){set_border_bottom_width(to_merge->a_border_bottom_width);}
        if(to_merge->a_border_left_width_modified){set_border_left_width(to_merge->a_border_left_width);}
        if(to_merge->a_border_right_width_modified){set_border_right_width(to_merge->a_border_right_width);}
        if(to_merge->a_border_top_width_modified){set_border_top_width(to_merge->a_border_top_width);}
        if(to_merge->a_color_modified){set_color(to_merge->a_color);}
        if(to_merge->a_font_modified){set_font(to_merge->a_font);}
        if(to_merge->a_font_size_modified){set_font_size(to_merge->a_font_size);}
        if(to_merge->a_margin_bottom_modified){set_margin_bottom(to_merge->a_margin_bottom);}
        if(to_merge->a_margin_left_modified){set_margin_left(to_merge->a_margin_left);}
        if(to_merge->a_margin_right_modified){set_margin_right(to_merge->a_margin_right);}
        if(to_merge->a_margin_top_modified){set_margin_top(to_merge->a_margin_top);}
        if(to_merge->a_max_width_modified){set_max_width(to_merge->a_max_width);}

        to_merge->a_fixed_height = a_fixed_height;to_merge->a_fixed_width = a_fixed_width;
    }
    void Text_Style::merge_style(Text_Style to_merge){a_datas.get()->merge_style(to_merge.a_datas.get());}

    // Returns if an XML attribute is for a text style
    bool text_style_from_xml_attribute(XML_Attribute* attribute, Text_Style style) {
        // Check attributes
        if(attribute->name == "alignment_horizontal") {
            Alignment_Horizontal needed_alignment = Alignment_Horizontal::H_Left;
            if(attribute->value == std::string("center")){needed_alignment = Alignment_Horizontal::H_Center;}
            style.set_alignment_horizontal(needed_alignment);return true;
        }
        else if(attribute->name == "background_color") {style.set_background_color(scls::Color::from_std_string(attribute->value));return true;}
        else if(attribute->name == std::string_view("color")) {style.set_color(scls::Color::from_std_string(attribute->value));return true;}
        else if(attribute->name == std::string_view("font")){std::string needed_font = attribute->value;if(contains_system_font(needed_font)){style.set_font(needed_font);}else{print("SCLS Image" ,"Warning", "The \"" + needed_font + "\" does not exist.");}}
        else if(attribute->name == std::string_view("font_size")){style.set_font_size(std::stoi(attribute->value));}
        else if(attribute->name == std::string_view("max_width")) {style.set_max_width(std::stoi(attribute->value));return true;}
        return false;
    }
    void text_style_from_xml(std::shared_ptr<XML_Text_Base> content, Text_Style style) {
        for(int j = 0;j<static_cast<int>(content.get()->xml_balise_attributes().size());j++) {
            XML_Attribute& current_attribute = content.get()->xml_balise_attributes()[j];
            std::string current_attribute_name = current_attribute.name;
            std::string current_attribute_value = current_attribute.value;

            // Check attributes
            text_style_from_xml_attribute(&current_attribute, style);
        }
    }

	// Load the built-ins balises
    void _Balise_Style_Container::_load_built_in_balises() {
        std::shared_ptr<Balise_Style_Datas> current_balise;

        // HTML styles

        // Create the <DOCTYPE> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = false;
        current_balise.get()->is_break_line = true;
        set_defined_balise("DOCTYPE", current_balise);
        // Create the <body> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("body", current_balise);
        // Create the <br> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = false;
        current_balise.get()->is_break_line = true;
        set_defined_balise("br", current_balise);
        // Create the <div> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        set_defined_balise<Balise_Style_Datas>("div", current_balise);
        // Create the <head> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("head", current_balise);
        // Create the <p> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        current_balise.get()->style.set_margin_bottom(16);current_balise.get()->style.set_margin_bottom(8);
        set_defined_balise<Balise_Style_Datas>("p", current_balise);
        // Create the <h1> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        current_balise.get()->style.set_alignment_horizontal(Alignment_Horizontal::H_Center);
        current_balise.get()->style.set_color(Color(255, 0, 0));current_balise.get()->style.set_font_size(50);
        current_balise.get()->style.set_margin_bottom(16);current_balise.get()->style.set_margin_bottom(8);
        set_defined_balise<Balise_Style_Datas>("h1", current_balise);
        // Create the <h2> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        current_balise.get()->style.set_font_size(35);
        current_balise.get()->style.set_margin_bottom(16);current_balise.get()->style.set_margin_bottom(8);
        set_defined_balise<Balise_Style_Datas>("h2", current_balise);
        // Create the <h3> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        current_balise.get()->style.set_font_size(30);
        current_balise.get()->style.set_margin_bottom(16);current_balise.get()->style.set_margin_bottom(8);
        set_defined_balise<Balise_Style_Datas>("h3", current_balise);
        // Create the <h4> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->is_paragraph = true;
        current_balise.get()->style.set_font_size(24);
        current_balise.get()->style.set_margin_bottom(16);current_balise.get()->style.set_margin_bottom(8);
        set_defined_balise<Balise_Style_Datas>("h4", current_balise);
        // Create the <html> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("html", current_balise);
        // Create the <important> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        current_balise.get()->style.set_color(Color(255, 0, 0));
        set_defined_balise<Balise_Style_Datas>("important", current_balise);
        // Create the <a> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise<Balise_Style_Datas>("a", current_balise);
        // Create the <span> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise<Balise_Style_Datas>("span", current_balise);

        // Mathematicals styles

        // Create the <frac> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("frac", current_balise);
        // Create the <math> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        if(contains_system_font("DejaVuMathTeXGyre")){current_balise.get()->style.set_font(get_system_font("DejaVuMathTeXGyre"));}
        else if(contains_system_font("NotoSansMath")){current_balise.get()->style.set_font(get_system_font("NotoSansMath"));}
        else if(contains_system_font("seguisym")){current_balise.get()->style.set_font(get_system_font("seguisym"));}
        else{print("Warning", "SCLS Image Michelangelo", "No mathematical police found");print_system_fonts();}
        set_defined_balise<Balise_Style_Datas>("math", current_balise);
        // Create the <frac> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mfrac", current_balise);
        // Create the <mi> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mi", current_balise);
        // Create the <mn> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mn", current_balise);
        // Create the <mo> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mo", current_balise);
        // Create the <mover> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mover", current_balise);
        // Create the <mrow> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mrow", current_balise);
        // Create the <msqrt> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("msqrt", current_balise);
        // Create the <msub> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("msub", current_balise);
        // Create the <msubsup> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("msubsup", current_balise);
        // Create the <msup> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("msup", current_balise);
        // Create the <mtable> style
		current_balise = std::make_shared<Balise_Style_Datas>();
		current_balise.get()->has_content = true;
		set_defined_balise("mtable", current_balise);
		// Create the <mtable> style
		current_balise = std::make_shared<Balise_Style_Datas>();
		current_balise.get()->has_content = true;
		set_defined_balise("mtd", current_balise);
		// Create the <mtable> style
		current_balise = std::make_shared<Balise_Style_Datas>();
		current_balise.get()->has_content = true;
		set_defined_balise("mtr", current_balise);
        // Create the <munder> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("munder", current_balise);
        // Create the <munderover> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("munderover", current_balise);
        // Create the <sub> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("sub", current_balise);
        // Create the <vec> style
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("mvec", current_balise);
        current_balise = std::make_shared<Balise_Style_Datas>();
        current_balise.get()->has_content = true;
        set_defined_balise("vec", current_balise);
    }

    // Returns the position in the text at a X position
    unsigned int Word_Datas::cursor_position_at_x(int x_position) {
        if(content().size() == 0 && a_characters_position.size() >= 0) return 0;

        int word_position = 0;
        while(word_position < static_cast<int>(a_characters_position.size()) && static_cast<int>(a_characters_position[word_position] + a_characters_width[word_position]) <= x_position) {
            word_position++;
        }

        if(word_position >= static_cast<int>(a_characters_position.size())) return content().size();
        if(static_cast<int>(x_position) - static_cast<int>(a_characters_position[word_position]) > static_cast<int>(a_characters_width[word_position] + a_characters_position[word_position]) - static_cast<int>(x_position)) {
            word_position++;
        }

        return word_position;
    };

    // Adds text in the block
    void Block_Datas::add_text(std::string text){
        if(content.get()->only_text()){content.get()->add_text(text);}
        else {
            int ns=content.get()->sub_texts().size();
            if(content.get()->sub_text(ns)->xml_balise_name()==std::string()){content.get()->sub_text(ns)->add_text(text);}
            else{content.get()->sub_text(ns)->add_sub_balise(text);}
        }
    };

    // Generate the image of the word
    void Text_Image_Word::generate_word() {
        // Base variables for the creation
        std::string path = style().font_path();
        if(path == ""){path = get_system_font(__default_font).font_path;}

        // Load the FreeType base system
        if(!_free_type_library_inited) {
            FT_Error error = FT_Init_FreeType(&_freetype_library);
            if ( error ) {
                print("Error", "SCLS", "Unable to load the FreeType engine.");
                return;
            }
            _free_type_library_inited = true;
        }
        FT_Face face;
        FT_Error error = FT_New_Face(_freetype_library, path.c_str(), 0, &face);
        if (!std::filesystem::exists(path)) {
            print("Error", "SCLS", "Unable to load the \"" + path + "\" font, it does not exist.");
            return;
        }
        else if ( error ) {
            print("Error", "SCLS", "Unable to load the \"" + path + "\" font.");
            return;
        }

        // Configure and load the FreeType glyph system
        error = FT_Select_Charmap(face, FT_ENCODING_UNICODE);
        error = FT_Set_Pixel_Sizes(face, 0, style().font_size());

        // Create each characters
        std::vector<__Image_Base*> characters;
        std::vector<unsigned int> characters_width;
        std::vector<int> characters_x;
        std::vector<int> cursor_pos;
        unsigned int final_character = 0; int current_character_level = 0;int max_current_character_level = 0;
        int max_height = 0;
        short min_bottom_position = 0;
        int to_add_font_size = 0;
        unsigned int total_width = 0;
        std::vector<unsigned int> y_pos;
        const std::string word = a_datas.get()->content();
        for(int i = 0;i<static_cast<int>(word.size());i++) {
            // Check the current character
            unsigned char current_character = word.at(i);
            if(utf_8_level(current_character) == 0 || current_character_level == 1) {
                // Generate each characters
                if(final_character != 0){current_character &= 0b00111111;}
                unsigned int to_compare_as_character = current_character;
                final_character |= to_compare_as_character;
                int cursor_position = 0;
                unsigned int real_width = 0;
                int y_position = 0;
                __Image_Base* image = _char_image(final_character, face, cursor_position, real_width, y_position, style().color());
                characters.push_back(image); characters_x.push_back(total_width);
                cursor_pos.push_back(total_width + cursor_position);
                if(cursor_pos[cursor_pos.size() - 1] < 0) cursor_pos[cursor_pos.size() - 1] = 0; // Avoid a little bug with X position
                // Calculate the position for the character
                if(static_cast<int>(image->height()) + y_position > max_height) max_height = image->height() + y_position;
                if(y_position < to_add_font_size) to_add_font_size = y_position;
                y_pos.push_back(y_position);
                if(y_position < min_bottom_position){min_bottom_position = y_position;}
                total_width += real_width;
                characters_width.push_back(real_width);
                final_character = 0; current_character_level = 0;max_current_character_level = 0;
            }
            else if(utf_8_level(current_character) == 1 || current_character_level == 2) {
                // Needs an UTF-8 leveling
                current_character &= 0b00011111;
                unsigned int to_compare_as_character = current_character;to_compare_as_character = to_compare_as_character << 6;
                final_character |= to_compare_as_character;
                current_character_level = 1;if(max_current_character_level == 0){max_current_character_level = 1;}
            }
            else if(utf_8_level(current_character) == 2) {
                // Needs an UTF-8 leveling
                current_character &= 0b00001111;
                unsigned int to_compare_as_character = current_character;
                to_compare_as_character = to_compare_as_character << 12;
                final_character |= to_compare_as_character;
                current_character_level = 2;max_current_character_level = 2;
            }
        }
        a_datas.get()->set_bottom_offset(min_bottom_position);
        a_datas.get()->set_characters_position(characters_x);
        a_datas.get()->set_characters_width(characters_width);
        a_datas.get()->set_top_offset(max_height - style().font_size());

        // Inverse each positions
        for(int i = 0;i<static_cast<int>(characters.size());i++) {
            if(characters[i] != 0) {
                y_pos[i] = max_height - (characters[i]->height() + y_pos[i]);
            }
        }

        // Create the final image and clear the memory
        a_datas.get()->set_width(total_width);
        a_last_image.reset(new __Image_Base(total_width, max_height - to_add_font_size, Color(0, 0, 0, 0)));
        unsigned char max_thread_number = 0;
        std::vector<unsigned int> positions = std::vector<unsigned int>();
        std::vector<std::thread*> threads = std::vector<std::thread*>();
        for(int i = 0;i<static_cast<int>(characters.size());i++) {
            if(characters[i] != 0) {
                if(max_thread_number > 0) {
                    if(threads.size() >= max_thread_number) {
                        for(int i = 0;i<static_cast<int>(threads.size());i++) {
                            threads[i]->join();
                            delete threads[i];
                        } threads.clear();
                    }

                    std::thread* current_thread = new std::thread(&Text_Image_Word::__word_letter, this, a_last_image.get(), characters[i], cursor_pos[i], y_pos[i]);
                    threads.push_back(current_thread);
                }
                else {__word_letter(a_last_image.get(), characters[i], cursor_pos[i], y_pos[i]);}
            }
        }

        // Join each threads
        for(int i = 0;i<static_cast<int>(threads.size());i++) {threads[i]->join();delete threads[i];}
        FT_Done_Face(face);
    };

    // Formats an unformatted <math> balise
    bool __is_math_mo(std::string to_test){
        if(to_test == std::string("+")){return true;}
        else if(to_test == std::string("=")){return true;}
        else if(to_test == std::string(",")){return true;}
        return false;
    }
    bool __is_math_mo(char to_test){std::string temp;temp+=to_test;return __is_math_mo(temp);}
    void __format_math_in_balise(std::shared_ptr<XML_Text_Base> text){
        // Asserts
        if(!text.get()->xml_balise_name().empty()&& text.get()->xml_balise_name() != std::string_view("math") && text.get()->xml_balise_name() != std::string_view("mfrac") && text.get()->xml_balise_name() != std::string_view("mrow")){return;}

        // Create the needed datas
        std::string current = std::string();
        int current_sub_balise = 0;
        std::string full_text = text.get()->text();

        #define ADD_CONTENT if(current != std::string()){text.get()->insert_sub_balise(current_sub_balise, std::string("<mi>") + current + std::string("</mi>"));current_sub_balise++;current=std::string();}

        // Browse the string
        for(int j = 0;j<static_cast<int>(full_text.size());j++){
            if(__is_math_mo(full_text.at(j))){
                ADD_CONTENT

                // Operator
                std::string op;op += full_text.at(j);
                text.get()->insert_sub_balise(current_sub_balise, std::string("<mo>") + op + std::string("</mo>"));
                current_sub_balise++;
            }
            else{current+=full_text.at(j);}
        }
        ADD_CONTENT

        // Undefine macro
        #undef ADD_CONTENT
    }
    void format_math(std::shared_ptr<XML_Text_Base> text){
        if(text.get()->only_text()){__format_math_in_balise(text);}
        else{
            // Browse the text (after that the text become a mother balise)
            for(std::size_t i = 0;i<text.get()->sub_texts().size();i++) {
                // Blank text
                if(text.get()->sub_texts().at(i).get()->only_text()) {__format_math_in_balise(text.get()->sub_texts().at(i));}

                // Special balises
                else if(text.get()->sub_texts().at(i).get()->xml_balise_name() == std::string_view("mball")) {
                    std::cout << "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDD" << std::endl;
                    text.get()->sub_texts().at(i).get()->parse_text("<mi>B</mi>");
                    text.get()->sub_texts().at(i).get()->set_xml_balise_name("mi");
                }

                // Else
                else {format_math(text.get()->sub_texts().at(i));}
            }
        }
    }

    // Get an utf-8 symbol from a text
	int utf_8_symbol_by_name(std::string name) {
        if(name == "mepsilon" || name == "epsilon") {return 949;}
        else if(name == "esh") {return 643;}
        else if(name == "maleph"){return 1488;}
        else if(name == "mand"){return 8743;}
        else if(name == "mapprox" || name == "mapproximatively") {return 8776;}
        else if(name == "mcomp") {return 8728;}
        else if(name == "mdelta") {return 916;}
        else if(name == "mequal") {return '=';}
        else if(name == "mequiv") {return 8801;}
        else if(name == "mequi") {return 8660;}
        else if(name == "mempty" || name == std::string_view("memptyset") || name == "mempty_set"){return 8709;}
        else if(name == "mexists") {return 8707;}
        else if(name == "mforall"){return 8704;}
        else if(name == "mimp" || name == "mimplies"){return 8658;}
        else if(name == "min"){return 8712;}
        else if(name == "mincluded"){return 8838;}
        else if(name == std::string_view("mincluded")){return 8838;}
        else if(name == std::string_view("mincluded_inversed")){return 8839;}
        else if(name == "mincluded_strict"){return 8842;}
        else if(name == "minfinity" || name == "minf"){return 8734;}
        else if(name == "mint"){return 8747;}
        else if(name == "minter"){return 8745;}
        else if(name == std::string_view("minteger")){return 8484;}
        else if(name == "mlambda"){return 955;}
        else if(name == "mlambdamaj"){return 923;}
        else if(name == "mlang"){return 10216;}
        else if(name == "mlt"){return 60;}
        else if(name == "mltequal"){return 8804;}
        else if(name == std::string_view("mgamma")){return 947;}
        else if(name == std::string_view("mgammamaj")){return 915;}
        else if(name == "mgt"){return 62;}
        else if(name == "mgtequal"){return 8805;}
        else if(name == std::string_view("mnatural")){return 8469;}
        else if(name == std::string_view("mno") || name == std::string_view("mnot")){return 172;}
        else if(name == "mnotequal"){return 8800;}
        else if(name == "mnotin"){return 8713;}
        else if(name == "mor"){return 8744;}
        else if(name == "mpartial") {return 948;}
        else if(name == std::string_view("mprod") || name == std::string_view("mproduct")){return 8719;}
        else if(name == "mrang"){return 10217;}
        else if(name == "mreal"){return 8477;}
        else if(name == "mroot"){return 8730;}
        else if(name == std::string_view("msigma")){return 963;}
        else if(name == std::string_view("msum")){return 8721;}
        else if(name == "mto"){return 10230;}
        else if(name == "mu") {return 956;}
        else if(name == "munion") {return 8746;}
        else if(name == "nabla") {return 2207;}
        else if(name == "mphi" || name == "phi") {return 632;}
        else if(name == "mpi" || name == "pi") {return 960;}
        else if(name == "mrho" || name == "rho") {return 961;}
        else if(name == "mtimes") {return 215;}
        return -1;
	}

	// Get an utf-8 symbol from a XML content
	void utf_8_symbol_xml(std::shared_ptr<XML_Text_Base> text, bool to_html) {
	    for(int i = 0;i<static_cast<int>(text.get()->sub_texts().size());i++) {
            int potential_symbol = utf_8_symbol_by_name(text.get()->sub_texts().at(i).get()->xml_balise_name());
            if(potential_symbol != -1) {
                // Other cases
                if(text.get()->sub_texts().at(i).get()->xml_balise_name() == std::string_view("msum") && text.get()->sub_texts().at(i).get()->xml_attributes().size() > 0){continue;}

                text.get()->sub_texts().at(i).get()->clear();
                text.get()->sub_texts().at(i).get()->set_xml_balise_name(std::string());
                if(to_html) {
                    char* c = new char[8];std::to_chars(c, c + 5, potential_symbol, 16);std::string symbol_to_str = c;delete[] c;c=0;
                    std::string needed_text = std::string("&#x") + symbol_to_str.substr(0, std::ceil(std::log(potential_symbol) / std::log(16))) + std::string(";");
                    if(text.get()->balise_in_hierarchy(std::string("math"))){text.get()->sub_texts().at(i).get()->set_xml_balise_name(std::string("mo"));}
                    text.get()->sub_texts().at(i).get()->parse_text(needed_text);
                }
                else {
                    std::string needed_text = std::string("");
                    add_utf_8(needed_text, potential_symbol);
                    if(text.get()->balise_in_hierarchy(std::string("math"))){text.get()->sub_texts().at(i).get()->set_xml_balise_name(std::string("mo"));}
                    text.get()->sub_texts().at(i).get()->parse_text(needed_text);
                }
            }
            else{utf_8_symbol_xml(text.get()->sub_texts().at(i), to_html);}
        }
	}

    // Generates the needed maths for a word
    std::shared_ptr<__Math_Part_Image> __generate_frac(std::shared_ptr<XML_Text_Base> content, Text_Style current_style, Text_Image_Block* needed_block) {
        // Asserts
        if(content.get()->sub_texts().size() <= 0){return std::shared_ptr<__Math_Part_Image>();}
        else if(content.get()->sub_texts().size() == 1){return needed_block->generate_maths(content.get()->sub_texts()[0], current_style);}

        // Draw the needed image
        Text_Style needed_style = current_style;
        std::shared_ptr<__Math_Part_Image> denominator = needed_block->generate_maths(content.get()->sub_texts()[1], needed_style);
        std::shared_ptr<__Math_Part_Image> numerator = needed_block->generate_maths(content.get()->sub_texts()[0], needed_style);
        // Draw the image to return
        int bar_width = current_style.font_size() / 10;
        int max_width = denominator.get()->image.get()->width(); if(numerator.get()->image.get()->width() > max_width){max_width = numerator.get()->image.get()->width();}
        int needed_size = denominator.get()->image.get()->height() + numerator.get()->image.get()->height() + bar_width * 3;
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(max_width, needed_size, current_style.background_color());
        // Paste the needed image
        int bar_length_offset = 1;
        image.get()->fill_rect(bar_length_offset, numerator.get()->image.get()->height() + bar_width, image.get()->width() - bar_length_offset * 2, bar_width, current_style.color());
        image.get()->paste(denominator.get()->image.get(), image.get()->width() / 2 - denominator.get()->image.get()->width() / 2, image.get()->height() - denominator.get()->image.get()->height());
        image.get()->paste(numerator.get()->image.get(), image.get()->width() / 2 - numerator.get()->image.get()->width() / 2, 0);
        to_return.get()->middle_bottom_offset = denominator.get()->image.get()->height() + bar_width + std::ceil(bar_width / 2);
        to_return.get()->middle_top_offset = numerator.get()->image.get()->height() + bar_width + std::floor(bar_width / 2);
        return to_return;
    }
    std::shared_ptr<__Math_Part_Image> __generate_nabla(Text_Style current_style) {
        // Draw the nabla
        int needed_size = current_style.font_size();
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(needed_size, needed_size, current_style.background_color());
        // Draw the triangle
        double line_width = static_cast<double>(needed_size) / 10.0;
        int first_line_width = 2;
        int first_x = 0; int first_y = 0;
        int second_x = needed_size / 2; int second_y = needed_size;
        int third_x = needed_size - 1; int third_y = 0;
        for(int i = 0;i<static_cast<int>(first_line_width);i++){image.get()->draw_line(first_x + i * line_width, first_y, second_x, second_y - i * line_width / 2.0, current_style.color(), line_width);}
        for(int i = 0;i<static_cast<int>(first_line_width);i++){image.get()->draw_line(first_x + i * line_width / 2.0, first_y + i * line_width, third_x - i * line_width / 2.0, third_y + i * line_width, current_style.color(), line_width);}
        image.get()->draw_line(second_x, second_y, third_x, third_y, current_style.color(), line_width);
        to_return.get()->middle_bottom_offset = std::ceil(image.get()->height() / 2);
        to_return.get()->middle_top_offset = std::floor(image.get()->height() / 2);
        return to_return;
    }
    std::shared_ptr<__Math_Part_Image> __generate_sub(std::shared_ptr<XML_Text_Base> content, Text_Style current_style, Text_Image_Block* needed_block) {
        // Draw the needed image
        Text_Style needed_style = current_style.new_child(); needed_style.set_font_size(current_style.font_size() / 2);
        std::shared_ptr<__Math_Part_Image> needed_part = needed_block->generate_maths(content, needed_style);
        std::shared_ptr<__Image_Base>& needed_image = needed_part.get()->image;
        // Draw the image to return
        int needed_size = current_style.font_size();
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(needed_image.get()->width(), needed_size, current_style.background_color());
        // Paste the needed image
        image.get()->paste(needed_image.get(), 0, image.get()->height() - needed_image.get()->height());
        to_return.get()->middle_bottom_offset = std::ceil(image.get()->height() / 2);
        to_return.get()->middle_top_offset = std::floor(image.get()->height() / 2);

        return to_return;
    }
    std::shared_ptr<__Math_Part_Image> __generate_subsup(std::shared_ptr<XML_Text_Base> content, Text_Style current_style, Text_Image_Block* needed_block) {
        // Asserts
        if(content.get()->sub_texts().size() <= 0){return std::shared_ptr<__Math_Part_Image>();}
        else if(content.get()->sub_texts().size() == 1){return needed_block->generate_maths(content.get()->sub_texts()[0], current_style);}

        // Analyse the part
        std::shared_ptr<XML_Text_Base> sub_part = content.get()->sub_texts()[0];
        std::shared_ptr<XML_Text_Base> sup_part = content.get()->sub_texts()[1];

        // Draw the needed image
        Text_Style needed_style = current_style.new_child();needed_style.set_font_size(needed_style.font_size() / 2);
        std::shared_ptr<__Math_Part_Image> sub = needed_block->generate_maths(sub_part, needed_style.new_child());
        std::shared_ptr<__Math_Part_Image> sup = needed_block->generate_maths(sup_part, needed_style.new_child());
        // Draw the image to return
        int max_width = std::max(sub.get()->image.get()->width(), sup.get()->image.get()->width());
        int needed_size = current_style.font_size(); //sub.get()->image.get()->height() + sup.get()->image.get()->height();
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(max_width, needed_size, current_style.background_color());
        // Paste the needed image
        image.get()->paste(sup.get()->image.get(), image.get()->width() / 2 - sup.get()->image.get()->width() / 2, 0);
        image.get()->paste(sub.get()->image.get(), image.get()->width() / 2 - sub.get()->image.get()->width() / 2, image.get()->height() - sub.get()->image.get()->height());
        to_return.get()->middle_bottom_offset = image.get()->height() / 2;//sub.get()->image.get()->height();
        to_return.get()->middle_top_offset = image.get()->height() / 2;//sup.get()->image.get()->height();
        return to_return;
    }
    std::shared_ptr<__Math_Part_Image> __generate_sup(std::shared_ptr<XML_Text_Base> content, Text_Style current_style, Text_Image_Block* needed_block) {
        if(content.get()->sub_texts().size() == 2) {
            return __generate_sup(content.get()->sub_texts().at(1), current_style, needed_block);
        }

        // Draw the needed image
        Text_Style new_style = current_style.new_child();
        int base_size = new_style.font_size();
        new_style.set_font_size(base_size / 2);
        std::shared_ptr<__Math_Part_Image> needed_part = needed_block->generate_maths(content, new_style);
        std::shared_ptr<__Image_Base>& needed_image = needed_part.get()->image;
        // Draw the image to return
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(needed_image.get()->width(), base_size, current_style.background_color());
        // Paste the needed image
        image.get()->paste(needed_image.get(), 0, 0);
        to_return.get()->middle_bottom_offset = std::ceil(image.get()->height() / 2);
        to_return.get()->middle_top_offset = std::floor(image.get()->height() / 2);
        return to_return;
    }
    std::shared_ptr<__Math_Part_Image> __generate_vector(std::shared_ptr<__Math_Part_Image> base_image, Text_Style current_style) {
        // Draw the nabla
        int needed_size = current_style.font_size() / 2;
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        to_return.get()->bottom_offset = base_image.get()->bottom_offset;
        to_return.get()->top_offset = needed_size;
        image = std::make_shared<__Image_Base>(current_style.font_size(), base_image.get()->image.get()->height() + needed_size, current_style.background_color());
        // Paste the image
        image.get()->paste(base_image.get()->image.get(), current_style.font_size() / 2 - base_image.get()->image.get()->width() / 2, needed_size);
        // Draw the vector
        image.get()->draw_arrow(image.get()->width() / 8, needed_size / 2, image.get()->width() - image.get()->width() / 8, needed_size / 2, current_style.color(), 0.4, 2);
        to_return.get()->middle_top_offset = needed_size + std::floor(base_image.get()->image.get()->height() / 2.0);
        to_return.get()->middle_bottom_offset = image.get()->height() - to_return.get()->middle_top_offset;
        return to_return;
    }

    //*********
	//
	// Text classes
	//
	//*********

	// Text_Image_Block constructor with a Block_Datas and an user defined type
    Text_Image_Block::Text_Image_Block(std::shared_ptr<_Balise_Style_Container> defined_balises, std::shared_ptr<Block_Datas> datas, Block_Type type) : a_defined_balises(defined_balises), a_datas(datas), a_type(type) {__set_text(a_datas.get()->content);};

    // Generate the next block / word of the block
    std::shared_ptr<Text_Image_Block> Text_Image_Block::generate_next_block(){return generate_next_block(a_current_object++);}
    std::shared_ptr<Text_Image_Block> Text_Image_Block::generate_next_block(int block_number) {
        // Cut the text by line and delete useless lines
        std::vector<std::shared_ptr<Block_Datas>>& needed_block_datas = a_blocks_datas;
        std::vector<std::shared_ptr<Text_Image_Block>>& needed_blocks = a_blocks;

        // Check if the line is modified or not
        std::shared_ptr<Text_Image_Block> current_block;
        if(block_number < static_cast<int>(needed_blocks.size())) {
            // Create the new block
            needed_blocks[block_number] = __generate_block(needed_block_datas.at(block_number));
            current_block = needed_blocks[block_number];
            current_block.get()->generate_words();
        }
        else {
            // Create the new word
            current_block = __generate_block(needed_block_datas.at(block_number));
            current_block.get()->generate_words();

            // Add the line
            needed_blocks.push_back(current_block);
        }

        return current_block;
    }
    std::shared_ptr<Text_Image_Word> Text_Image_Block::generate_next_word(){return generate_next_word(a_current_object++);}
    std::shared_ptr<Text_Image_Word> Text_Image_Block::generate_next_word(int word_number) {
        // Cut the text by line and delete useless lines
        std::vector<std::shared_ptr<Word_Datas>>& needed_word_datas = a_words_datas;
        std::vector<std::shared_ptr<Text_Image_Word>>& needed_words = a_words;

        // Check if the line is modified or not
        std::shared_ptr<Text_Image_Word> current_word;
        if(word_number < static_cast<int>(needed_words.size())) {
            if(needed_word_datas.at(word_number).get()->is_special()){needed_words[word_number].reset();int space_size = a_words_datas.at(word_number).get()->style().font_size() / 2;needed_word_datas.at(word_number).get()->characters_width().clear();needed_word_datas.at(word_number).get()->characters_width().push_back(space_size);}
            else {
                // Create the new word
                needed_words[word_number] = __generate_word(needed_word_datas.at(word_number));
                current_word = needed_words[word_number];
            }
        }
        else {
            if(needed_word_datas.at(word_number).get()->is_special()){needed_words.push_back(current_word);int space_size = a_words_datas.at(word_number).get()->style().font_size() / 2;needed_word_datas.at(word_number).get()->characters_width().clear();needed_word_datas.at(word_number).get()->characters_width().push_back(space_size);}
            else{
                // Create the new word
                current_word = __generate_word(needed_word_datas.at(word_number));

                // Add the word
                needed_words.push_back(current_word);
            }
        }

        return current_word;
    }

    // Generate a block / word of the block
    std::shared_ptr<Text_Image_Block> Text_Image_Block::__generate_block(std::shared_ptr<Block_Datas> datas, Image block_image) {
        // Create the block
        std::shared_ptr<Text_Image_Block> to_return = Text_Image_Block::__generate_block(datas);
        to_return.get()->a_fixed_image = block_image.image_shared_ptr();
        to_return.get()->a_last_image = to_return.get()->a_fixed_image;
        return to_return;
    }
    std::shared_ptr<Text_Image_Block> Text_Image_Block::__generate_block(std::shared_ptr<Block_Datas> datas) {
        // Create the block
        std::string balise_name = datas.get()->content.get()->xml_balise_name();
        std::shared_ptr<Text_Image_Block> to_return = __create_block(datas);
        Balise_Style_Datas* needed_balise = defined_balises()->defined_balise_style(balise_name);
        if(needed_balise!= 0){datas.get()->global_style.set_block_style(needed_balise->style);}

        return to_return;
    }
    std::shared_ptr<Text_Image_Word> Text_Image_Block::__generate_word(std::shared_ptr<Word_Datas> datas) {
        // Create the word
        std::shared_ptr<Text_Image_Word> to_return = __create_word(datas);
        to_return.get()->generate_word();
        return to_return;
    }
    std::shared_ptr<Text_Image_Word> Text_Image_Block::__generate_word(std::string datas, Text_Style current_style) {return __generate_word(std::make_shared<Word_Datas>(datas, current_style));}

    // Generates all the blocks / lines
    void Text_Image_Block::generate_blocks(bool entirely){if(entirely){free_memory();}__regenerate_blocks();};;
    void Text_Image_Block::generate_blocks(){generate_blocks(true);};
    void Text_Image_Block::__regenerate_blocks() {reset_generation();for(int i = 0;i<static_cast<int>(a_blocks_datas.size());i++) {generate_next_block(i);}place_datas();};
    void Text_Image_Block::generate_words(bool entirely){if(entirely){free_memory();}__regenerate_words();};;
    void Text_Image_Block::generate_words(){generate_words(true);};
    void Text_Image_Block::__regenerate_words() {reset_generation();for(int i = 0;i<static_cast<int>(a_words_datas.size());i++) {generate_next_word(i);}place_datas();};

    // Add text to the block
    void Text_Image_Block::add_text(String first_text) {
        // Modify the text
        String text_plain = defined_balises()->to_plain_text(first_text);
        String text_to_modify = text();
        int cursor_position = cursor_position_in_full_text();
        if(cursor_position > static_cast<int>(text_to_modify.size())) cursor_position = text_to_modify.size();
        String final_text = text_to_modify.substr(0, cursor_position) + first_text + text_to_modify.substr(cursor_position, text_to_modify.size() - cursor_position);
        set_text(final_text);

        // Move the cursor
        set_cursor_position_in_plain_text(cursor_position_in_plain_text() + text_plain.size());

        /*// Modify the image
        int line_number = line_number_at_position(cursor_position);
        int needed_line = first_text.count("</br>");
        // Add the needed lines
        if(line_number < static_cast<int>(a_lines.size())) {
            if(a_lines[line_number] != 0) {a_lines[line_number]->set_modified(true);} line_number++;
            for(int i = 0;i<needed_line;i++) {a_lines.insert(a_lines.begin() + line_number + i, 0); line_number++;}
            // Edit the next lines
            //for(;line_number<static_cast<int>(a_lines.size());line_number++) {a_lines[line_number]->set_modified(true);}
        }//*/
    };

    // Calculate the new position of the cursor
    void Text_Image_Block::calculate_cursor_position() {
        // Get some needed datas
        XML_Text_Base* needed_content = content();
        int needed_position = cursor_position_in_plain_text();

        if(needed_content->only_text()) {
            int current_pos = 0;int current_x = 0;int current_y = 0;
            for(int i = 0;i<static_cast<int>(a_words.size());i++) {
                if(a_words_datas.at(i).get()->is_space()) {
                    int space_size = a_words_datas.at(i).get()->style().font_size() / 2;
                    current_x = a_words_datas.at(i).get()->x_position() + space_size;
                    current_y = a_words_datas.at(i).get()->y_position();

                    if(current_pos + 1 >= needed_position){break;}
                    else{current_pos++;}
                }
                else{
                    // Actual word
                    int current_size = a_words_datas.at(i).get()->content().size();
                    current_x = a_words_datas.at(i).get()->x_position();
                    current_y = a_words_datas.at(i).get()->y_position() + a_words_datas.at(i).get()->top_offset();
                    if(current_pos + current_size >= needed_position){
                        if(a_words_datas.at(i).get()->characters_width().size() > 0) {
                            // Handle the X
                            int j = 0;
                            while(current_pos < needed_position){
                                current_x += a_words_datas.at(i).get()->characters_width().at(j);
                                current_pos++;
                                j++;
                            }
                        }
                        break;
                    }
                    else{current_pos += current_size;}
                }
            }

            // Set the result
            a_cursor_x = current_x;
            a_cursor_y = current_y;
        }
        else {
            int current_pos = 0;int current_x = 0;int current_y = 0;
            for(int i = 0;i<static_cast<int>(a_blocks.size());i++) {
                // Actual block
                int current_size = a_blocks_datas.at(i).get()->plain_text().size();
                current_x = a_blocks_datas.at(i).get()->x_position();current_y = a_blocks_datas.at(i).get()->y_position();

                // Correction
                if(a_blocks_datas.at(i).get()->balise_datas()->is_paragraph || a_blocks_datas.at(i).get()->balise_datas()->is_break_line){current_size = 1;}
                if(current_pos + current_size > needed_position - 1){
                    // Base value
                    a_blocks.at(i).get()->set_cursor_position_in_plain_text(needed_position - current_pos);
                    current_x += a_blocks.at(i).get()->cursor_x();
                    current_y += a_blocks.at(i).get()->cursor_y();
                    break;
                }
                else{current_pos += current_size;}
            }

            // Set the result
            a_cursor_x = current_x;
            a_cursor_y = current_y;
        }
    }

    // Free the memory of the line
    void Text_Image_Block::free_memory() {a_blocks.clear();a_words.clear();}

    // Generates a piece of math in the block
    std::shared_ptr<__Math_Part_Image> __generate_table(std::shared_ptr<XML_Text_Base> xml_content, Text_Style current_style) {
		// Load the needed datas
		std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
		std::shared_ptr<__Image_Base>& image = to_return.get()->image;

		// Get the needed datas
		int dimension_x = 0; int dimension_y = xml_content.get()->sub_texts().size();
		for(int i = 0;i<static_cast<int>(xml_content.get()->sub_texts().size());i++) {
			int current_dimension = xml_content.get()->sub_texts().at(i).get()->sub_texts().size();
			if(current_dimension > dimension_x){dimension_x = current_dimension;}
		}

        // Draw the table
		Text_Image_Generator gen;Text_Image_Generator* generator = &gen;
		std::vector<std::vector<std::shared_ptr<__Image_Base>>> images = std::vector<std::vector<std::shared_ptr<__Image_Base>>>(dimension_y, std::vector<std::shared_ptr<__Image_Base>>(dimension_x));
		// Create each images
		std::vector<int> max_height = std::vector<int>(dimension_y);
		std::vector<int> max_width = std::vector<int>(dimension_x);
		for(int i = 0;i<dimension_x;i++) {
			// Get each sub-matrices
			for(int j = 0;j<dimension_y;j++) {
				// Get each images
				int x = i; int y = j;
				std::shared_ptr<__Image_Base> current_image = generator->image_shared_ptr(xml_content.get()->sub_texts().at(y).get()->sub_texts().at(x), current_style);
				if(max_height[y] < current_image.get()->height()){max_height[y] = current_image.get()->height();}
				if(max_width[x] < current_image.get()->width()){max_width[x] = current_image.get()->width();}
				images[y][x] = current_image;
			}
		}

		// Create the formating
		int end_start_limit_width = max_width[0] / 2;
		int end_width = 2;
		int separation_width = current_style.font_size();
		int start_width = 2;

		// Create the final image
		int total_height = 0; for(int i = 0;i<static_cast<int>(max_height.size());i++){total_height+=max_height[i];}
		total_height += start_width * 4;
		int total_width = 0; for(int i = 0;i<static_cast<int>(max_width.size());i++){total_width+=max_width[i];}
		total_width += (static_cast<int>(max_width.size()) - 1) * separation_width + (end_width + start_width) * 2;
		int current_x = 0; int current_y = start_width * 2;
		image = std::make_shared<__Image_Base>(total_width, total_height, current_style.background_color());
		image.get()->fill_rect(0, 0, start_width, image.get()->height(), current_style.color());
		image.get()->fill_rect(0, 0,end_start_limit_width, start_width, current_style.color());
		image.get()->fill_rect(0, image.get()->height() - start_width, end_start_limit_width, start_width, current_style.color());
		current_x += start_width * 2;
		// Draw each fractions
		for(int i = 0;i<static_cast<int>(images.size());i++){
			for(int j = 0;j<static_cast<int>(images[i].size());j++){
				int needed_x = current_x + ((max_width[j] / 2) - (images[i][j].get()->width() / 2));
				image.get()->paste(images[i][j].get(), needed_x, current_y);
				current_x += max_width[j];
				// Draw the separation
				if(j < static_cast<int>(images[i].size()) - 1) {
					current_x += separation_width;
				}
			}
			current_x = start_width * 2;
			current_y += max_height[i];
		}
		image.get()->fill_rect(image.get()->width() - end_width, 0, end_width, image.get()->height(), current_style.color());
		image.get()->fill_rect(image.get()->width() - end_start_limit_width, 0, end_start_limit_width, start_width, current_style.color());
		image.get()->fill_rect(image.get()->width() - end_start_limit_width, image.get()->height() - start_width, end_start_limit_width, start_width, current_style.color());
		current_x += end_width;

		// Return the result
		to_return.get()->middle_bottom_offset = std::ceil(image.get()->height() / 2);
		to_return.get()->middle_top_offset = std::floor(image.get()->height() / 2);
		return to_return;
	}
    std::shared_ptr<__Math_Part_Image> __generate_text_for_maths(std::string text, Text_Style current_style, Text_Image_Block* block) {
        std::shared_ptr<Text_Image_Word> needed_word = block->__generate_word(text, current_style);
        if(needed_word.get() != 0){
            std::shared_ptr<__Math_Part_Image> to_add = std::make_shared<__Math_Part_Image>();
            to_add.get()->image = needed_word.get()->image_shared_pointer();
            to_add.get()->middle_top_offset = std::floor(static_cast<double>(to_add.get()->image.get()->height() + needed_word.get()->bottom_offset()) / 2.0);
            to_add.get()->middle_bottom_offset = to_add.get()->image.get()->height() - to_add.get()->middle_top_offset;
            return to_add;
        } return std::shared_ptr<__Math_Part_Image>();
    }
    std::shared_ptr<__Math_Part_Image> __generate_root(std::shared_ptr<XML_Text_Base> content, Text_Style current_style, Text_Image_Block* needed_block) {
        // Draw the needed image
        Text_Style needed_style = current_style.new_child();
        std::shared_ptr<__Math_Part_Image> needed_part = needed_block->generate_maths(content, needed_style);
        std::shared_ptr<__Image_Base>& needed_image = needed_part.get()->image;

        // Get the root text
        int bar_width = current_style.font_size() / 20;
        std::string temp = std::string();add_utf_8(temp, 8730);
        std::shared_ptr<__Math_Part_Image> root = __generate_text_for_maths(temp, current_style.new_child(), needed_block);
        std::shared_ptr<__Image_Base>& root_image = root.get()->image;
        root_image = root_image.get()->resize_adaptative_height(needed_image.get()->height() + bar_width);

        // Draw the image to return
        int needed_size = std::max(needed_image.get()->height(), root_image.get()->height());
        int needed_width = needed_image.get()->width() + root_image.get()->width();
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(needed_width, needed_size, current_style.background_color());
        to_return.get()->middle_bottom_offset = root.get()->middle_bottom_offset;
        // Paste the needed image
        image.get()->paste(root_image.get(), 0, image.get()->height() - root_image.get()->height());
        image.get()->paste(needed_image.get(), root_image.get()->width(), image.get()->height() - needed_image.get()->height());
        to_return.get()->middle_bottom_offset = std::ceil(image.get()->height() / 2);
        to_return.get()->middle_top_offset = std::floor(image.get()->height() / 2);

        // Trace the bar
        bool trace = false;
        if(trace) {
            if(bar_width < 1){bar_width = 1;}
            int x = root_image.get()->width();
            int y = image.get()->height() - root_image.get()->height();
            image.get()->fill_rect(x, y, needed_image.get()->width(), bar_width, current_style.color());
        }

        return to_return;
    }
    void __generate_maths_one_balise_built_in(std::string needed_balise_name, int& bottom_offset, std::shared_ptr<XML_Text_Base> content, Text_Style current_style, int& needed_height, int& needed_middle_bottom_offset, int& needed_middle_top_offset, std::vector<std::shared_ptr<__Math_Part_Image>>& needed_parts, int& needed_width, int& top_offset, Text_Image_Block* block) {
        std::shared_ptr<__Math_Part_Image> needed_part;
        int potential_symbol = utf_8_symbol_by_name(needed_balise_name);
        if(potential_symbol != -1) {std::string text = std::string(""); add_utf_8(text, potential_symbol);needed_part = __generate_text_for_maths(text, current_style.new_child(), block);}
        else if(needed_balise_name == "mfrac" || needed_balise_name == "frac") {needed_part = __generate_frac(content, current_style.new_child(), block);}
        else if(needed_balise_name == "msqrt" || needed_balise_name == "sqrt") {needed_part = __generate_root(content, current_style.new_child(), block);}
        else if(needed_balise_name == "msub" || needed_balise_name == "sub") {needed_part = __generate_sub(content, current_style.new_child(), block);}
        else if(needed_balise_name == "msup") {needed_part = __generate_sup(content, current_style.new_child(), block);}
        else if(needed_balise_name == "msubsup") {needed_part = __generate_subsup(content, current_style.new_child(), block);}
        else if(needed_balise_name == "mtable") {needed_part = __generate_table(content, current_style.new_child());}
        else if(needed_balise_name == "mvec" || needed_balise_name == "vec") {needed_part = __generate_vector(block->generate_maths(content, current_style.new_child()), current_style);}
        else {
            needed_part = block->__generate_maths_one_balise(needed_balise_name, bottom_offset, content, current_style, needed_height, needed_middle_bottom_offset, needed_middle_top_offset, needed_parts, needed_width, top_offset, block);
            if(!content.get()->only_text()){needed_part = block->generate_maths(content, current_style.new_child());}
        }

        // Validation of the image
        if(needed_part.get() != 0) {
            needed_part.get()->balise = content.get()->xml_balise();
            // Handle height and width
            if(needed_middle_bottom_offset < needed_part.get()->middle_bottom_offset){needed_middle_bottom_offset = needed_part.get()->middle_bottom_offset;}
            if(needed_middle_top_offset < needed_part.get()->middle_top_offset){needed_middle_top_offset = needed_part.get()->middle_top_offset;}
            needed_width += needed_part.get()->image.get()->width();
            // Handle offsets
            needed_parts.push_back(needed_part);
        }
    };
    std::shared_ptr<__Math_Part_Image> Text_Image_Block::__generate_maths_one_balise(std::string needed_balise_name, int& bottom_offset, std::shared_ptr<XML_Text_Base> content, Text_Style current_style, int& needed_height, int& needed_middle_bottom_offset, int& needed_middle_top_offset, std::vector<std::shared_ptr<__Math_Part_Image>>& needed_parts, int& needed_width, int& top_offset, Text_Image_Block* block){return __generate_text_for_maths(content.get()->text(), current_style.new_child(), block);}
    std::shared_ptr<__Math_Part_Image> Text_Image_Block::generate_maths(std::shared_ptr<XML_Text_Base> content, Text_Style current_style) {
        // Cut the block
        std::vector<std::shared_ptr<__Math_Part_Image>> needed_parts = std::vector<std::shared_ptr<__Math_Part_Image>>();
        int bottom_offset = 0; int needed_height = 0; int needed_width = 0; int top_offset = 0;
        int middle_bottom_offset = 0; int middle_top_offset = 0;
        std::shared_ptr<__Math_Part_Image> to_return = std::make_shared<__Math_Part_Image>();

        // EXPERIMENTAL
        current_style.set_block_style(reinterpret_cast<Balise_Style_Datas*>(a_defined_balises->defined_balise("math"))->style);

        if(content.get()->only_text()) {
            // If the content is only a text
            __generate_maths_one_balise_built_in(std::string(""), bottom_offset, content, current_style, needed_height, middle_bottom_offset, middle_top_offset, needed_parts, needed_width, top_offset, this);
        }
        else {
            // Analyse each blocks
            for(int i = 0;i<static_cast<int>(content.get()->sub_texts().size());i++) {
                std::string needed_balise_name = content.get()->sub_texts()[i].get()->xml_balise_name();
                __generate_maths_one_balise_built_in(needed_balise_name, bottom_offset, content.get()->sub_texts()[i], current_style, needed_height, middle_bottom_offset, middle_top_offset, needed_parts, needed_width, top_offset, this);
            }
        }

        // Returns the image
        int current_x = 0; int current_y = 0;
        int final_height = middle_bottom_offset + middle_top_offset;
        std::shared_ptr<__Image_Base>& image = to_return.get()->image;
        image = std::make_shared<__Image_Base>(needed_width, final_height, current_style.background_color());
        to_return.get()->middle_bottom_offset = middle_bottom_offset; to_return.get()->middle_top_offset = middle_top_offset;
        for(int i = 0;i<static_cast<int>(needed_parts.size());i++) {
            // Paste the image
            // Calculate the Y position
            current_y = middle_top_offset - needed_parts[i].get()->middle_top_offset;
            image.get()->paste(needed_parts[i].get()->image.get(), current_x, current_y);
            // Update the image
            current_x += needed_parts[i].get()->image.get()->width();
            needed_parts[i].reset();
        }

        // Handle the size of the image
        if(current_style.max_width() > 0 && image.get()->width() > current_style.max_width()){image = image.get()->resize_adaptative_width(current_style.max_width(), true);}

        // Return the result
        return to_return;
    }

    // Draw the elements on an image
    void Text_Image_Block::__image_draw_blocks(__Image_Base* to_return) {
        // Draw the final image
        unsigned int current_x = a_start_x;
        unsigned int current_y = 0;
        unsigned char a_line_pasting_max_thread_number = 0;
        std::vector<std::thread*> threads = std::vector<std::thread*>();

        // Draw the border
        to_return->fill_rect(0, 0, global_style().border_left_width(), to_return->height(), global_style().border_color());
        to_return->fill_rect(0, to_return->height() - global_style().border_bottom_width(), to_return->width(), global_style().border_bottom_width(), global_style().border_color());
        to_return->fill_rect(0, 0, to_return->width(), global_style().border_top_width(), global_style().border_color());
        to_return->fill_rect(to_return->width() - global_style().border_right_width(), 0, global_style().border_right_width(), to_return->height(), global_style().border_color());

        // Draw the blocks
        for(int i = 0;i<static_cast<int>(blocks().size());i++) {
            Text_Image_Block* current_block = blocks().at(i).get();
            if(current_block != 0) {
                __Image_Base* current_image = current_block->image();
                if(current_image != 0) {
                    // Alignment
                    if(global_style().alignment_horizontal() == H_Center){current_x = to_return->width() / 2 - current_image->width() / 2;}

                    if(a_line_pasting_max_thread_number > 0) {
                        // Check for the number of thread
                        if(static_cast<int>(threads.size()) > a_line_pasting_max_thread_number) {
                            // Wait to each thread to finish
                            for(int i = 0;i<static_cast<int>(threads.size());i++) {
                                threads[i]->join();
                                delete threads[i];
                            } threads.clear();
                        }

                        int current_width = current_image->width();
                        unsigned int height_to_apply = current_image->height();
                        std::thread* current_thread = new std::thread(&Text_Image_Block::__image_paste, this, to_return, current_image, current_x + global_style().border_left_width(), current_y + global_style().border_top_width());
                        threads.push_back(current_thread);

                        // Finish the result
                        current_x += current_width;
                        current_y += height_to_apply;
                    }
                    else {
                        // Get the datas
                        Text_Style style_to_apply = current_block->global_style();
                        int current_width = current_image->width();
                        int x_to_apply = current_block->datas()->x_position();
                        int y_to_apply = current_block->datas()->y_position();

                        // Paste the word
                        Text_Image_Block::__image_paste(to_return, current_image, x_to_apply, y_to_apply);

                        // Finish the result
                        current_x += current_width;
                    }
                }
            }
        }

        // Wait to each thread to finish
        for(int i = 0;i<static_cast<int>(threads.size());i++) {threads[i]->join();delete threads[i];} threads.clear();
    }
    void Text_Image_Block::__image_draw_words(__Image_Base* to_return) {
        // Draw the final image
        unsigned int current_x = 0;
        unsigned int current_y = 0;
        unsigned char a_line_pasting_max_thread_number = 0;
        std::vector<std::thread*> threads = std::vector<std::thread*>();

        // Draw the border
        to_return->fill_rect(0, 0, global_style().border_left_width(), to_return->height(), global_style().border_color());
        to_return->fill_rect(0, to_return->height() - global_style().border_bottom_width(), to_return->width(), global_style().border_bottom_width(), global_style().border_color());
        to_return->fill_rect(0, 0, to_return->width(), global_style().border_top_width(), global_style().border_color());
        to_return->fill_rect(to_return->width() - global_style().border_right_width(), 0, global_style().border_right_width(), to_return->height(), global_style().border_color());

        // Draw the words
        for(int i = 0;i<static_cast<int>(words().size());i++) {
            Text_Image_Word* current_word = words().at(i).get();
            if(current_word != 0) {
                __Image_Base* current_image = current_word->image();
                if(current_image != 0) {
                    // Alignment
                    //if(global_style().alignment_horizontal() == H_Center){current_x = to_return->width() / 2 - current_image->width() / 2;}

                    if(a_line_pasting_max_thread_number > 0) {
                        // Check for the number of thread
                        if(static_cast<int>(threads.size()) > a_line_pasting_max_thread_number) {
                            // Wait to each thread to finish
                            for(int i = 0;i<static_cast<int>(threads.size());i++) {
                                threads[i]->join();
                                delete threads[i];
                            } threads.clear();
                        }

                        int current_width = current_image->width();
                        unsigned int height_to_apply = current_image->height();
                        int x_to_apply = current_word->x_position();
                        int y_to_apply = current_word->y_position();
                        std::thread* current_thread = new std::thread(&Text_Image_Block::__image_paste, this, to_return, current_image, x_to_apply, y_to_apply);
                        threads.push_back(current_thread);

                        // Finish the result
                        current_x += current_width;
                        current_y += height_to_apply;
                    }
                    else {
                        // Get the datas
                        Text_Style style_to_apply = current_word->style();
                        int current_width = current_image->width();
                        int x_to_apply = current_word->x_position();
                        int y_to_apply = current_word->y_position();

                        // Paste the word
                        Text_Image_Block::__image_paste(to_return, current_image, x_to_apply, y_to_apply);

                        // Finish the result
                        current_x += current_width;
                    }
                }
            }
            else {
                // Special word
                if(words_datas().at(i).get()->is_space()){current_x += words_datas().at(i).get()->style().font_size() / 2;}
            }
        }

        // Wait to each thread to finish
        for(int i = 0;i<static_cast<int>(threads.size());i++) {
            threads[i]->join();
            delete threads[i];
        } threads.clear();
    }
    // Generates and returns an image with the block on it
    __Image_Base* Text_Image_Block::image() {return image(Image_Generation_Type::IGT_Full);};
    __Image_Base* Text_Image_Block::image(Image_Generation_Type generation_type) {
        // Fixed image
        if(a_fixed_image.get() != 0){a_last_image = a_fixed_image;return a_fixed_image.get();}

        // Generate the block
        if(generation_type == Image_Generation_Type::IGT_Full) {if(content()->only_text()){generate_words();}else{generate_blocks();}}
        else if(generation_type == Image_Generation_Type::IGT_Size) {place_datas();}

        if(a_math_datas.get() != 0) {a_last_image = a_math_datas.get()->image;return a_last_image.get();}
        else if(content()->only_text()) {
            // Draw the final image
            int& max_width = a_datas.get()->max_width;
            std::vector<std::thread*> threads = std::vector<std::thread*>();
            int& total_height = a_datas.get()->total_height;
            int image_height = total_height;
            if(image_height < global_style().font_size()){image_height = global_style().font_size();}
            image_height += global_style().border_bottom_width() + global_style().border_top_width() + datas()->max_last_line_bottom_offset;
            __Image_Base* to_return = new __Image_Base(max_width + global_style().border_left_width() + global_style().border_right_width(), image_height, global_style().background_color());

            // Draw the transparent part
            if(static_cast<int>(lines_size().size()) > 0 && a_start_x > 0){to_return->fill_rect_force(0, 0, a_start_x, lines_size().at(0).y(), 0, 0, 0, 0);}

            // Draw the words
            __image_draw_words(to_return);

            // Returns the result
            a_last_image.reset(to_return);
            return to_return;
        }

        // Draw the final image
        unsigned int current_x = a_start_x;
        unsigned int current_y = 0;
        unsigned char a_line_pasting_max_thread_number = 0;
        int& max_width = a_datas.get()->max_width;
        std::vector<std::thread*> threads = std::vector<std::thread*>();
        int& total_height = a_datas.get()->total_height;
        int image_height = total_height;
        if(image_height < global_style().font_size()){image_height = global_style().font_size();}
        image_height += global_style().border_bottom_width() + global_style().border_top_width() + datas()->max_last_line_bottom_offset;
        __Image_Base* to_return = new __Image_Base(max_width + global_style().border_left_width() + global_style().border_right_width(), image_height, global_style().background_color());

        // Draw the border
        to_return->fill_rect(0, 0, global_style().border_left_width(), to_return->height(), global_style().border_color());
        to_return->fill_rect(0, to_return->height() - global_style().border_bottom_width(), to_return->width(), global_style().border_bottom_width(), global_style().border_color());
        to_return->fill_rect(0, 0, to_return->width(), global_style().border_top_width(), global_style().border_color());
        to_return->fill_rect(to_return->width() - global_style().border_right_width(), 0, global_style().border_right_width(), to_return->height(), global_style().border_color());

        // Draw the blocks
        for(int i = 0;i<static_cast<int>(blocks().size());i++) {
            Text_Image_Block* current_block = blocks().at(i).get();
            if(current_block != 0) {
                __Image_Base* current_image = current_block->image();
                if(current_image != 0) {
                    // Alignment
                    if(global_style().alignment_horizontal() == H_Center){current_x = to_return->width() / 2 - current_image->width() / 2;}

                    if(a_line_pasting_max_thread_number > 0) {
                        // Check for the number of thread
                        if(static_cast<int>(threads.size()) > a_line_pasting_max_thread_number) {
                            // Wait to each thread to finish
                            for(int i = 0;i<static_cast<int>(threads.size());i++) {
                                threads[i]->join();
                                delete threads[i];
                            } threads.clear();
                        }

                        int current_width = current_image->width();
                        unsigned int height_to_apply = current_image->height();
                        std::thread* current_thread = new std::thread(&Text_Image_Block::__image_paste, this, to_return, current_image, current_x + global_style().border_left_width(), current_y + global_style().border_top_width());
                        threads.push_back(current_thread);

                        // Finish the result
                        current_x += current_width;
                        current_y += height_to_apply;
                    }
                    else {
                        // Get the datas
                        Text_Style style_to_apply = current_block->global_style();
                        int current_width = current_image->width();
                        int x_to_apply = current_block->datas()->x_position();
                        int y_to_apply = current_block->datas()->y_position();

                        // Paste the word
                        Text_Image_Block::__image_paste(to_return, current_image, x_to_apply, y_to_apply);

                        // Finish the result
                        current_x += current_width;
                    }
                }
            }
        }

        // Wait to each thread to finish
        for(int i = 0;i<static_cast<int>(threads.size());i++) {threads[i]->join();delete threads[i];} threads.clear();

        a_last_image.reset(to_return);
        return to_return;
    }

    // Places the datas in the block
    void Text_Image_Block::place_datas() {
        // Get the datas
        int& max_width = a_datas.get()->max_width;
        int& total_height = a_datas.get()->total_height;
        // Update the datas
        int current_line_width = a_start_x;
        max_width = 0;total_height = 0;
        a_lines_size.clear();
        a_lines_words.clear();

        // Get the good text
        XML_Text_Base* needed_content = content();
        if(a_math_datas.get() != 0){a_paste_x = a_start_x;}
        else if(needed_content->only_text()) {
            // Set the position
            unsigned int current_x = a_start_x;
            unsigned int current_y = 0;
            int line_height = 0;
            std::vector<std::shared_ptr<Text_Image_Word>> line_words;
            for(int i = 0;i<static_cast<int>(a_words.size());i++) {
                // Special characters
                if(a_words_datas.at(i).get()->is_space()){
                    int space_size = a_words_datas.at(i).get()->style().font_size() / 2;
                    a_words_datas.at(i).get()->set_x_position(current_x);
                    int y_to_apply = current_y + global_style().border_top_width() - (a_words_datas.at(i).get()->top_offset());
                    a_words_datas.at(i).get()->set_y_position(y_to_apply);

                    // Needed modifications
                    current_x += space_size;
                    current_line_width += space_size;
                    continue;
                }

                // Creates the image (if not created)
                scls::__Image_Base* word_image = a_words.at(i).get()->image();
                if(word_image == 0){continue;}

                // Check the max width and height
                int current_height = word_image->height();
                int current_width = word_image->width();

                // Line jump
                if(global_style().max_width() > 0 && current_line_width > 0 && current_line_width + current_width > global_style().max_width()){
                    max_width = std::max(current_line_width, max_width);
                    a_lines_size.push_back(scls::Point_2D(current_line_width, line_height));
                    a_lines_words.push_back(line_words);line_words.clear();
                    current_line_width = 0;
                    current_x = 0;
                    current_y += line_height;
                    total_height += line_height;
                    line_height = 0;
                    datas()->max_last_line_bottom_offset = 0;
                }

                // Check the position
                current_line_width += current_width;
                line_height = std::max(line_height, current_height - a_words_datas.at(i).get()->top_offset());
                line_words.push_back(a_words.at(i));
                a_words_datas.at(i).get()->set_x_position(current_x);
                current_x += current_width;
                // Y position
                int y_to_apply = current_y + global_style().border_top_width() - (a_words_datas.at(i).get()->top_offset());
                a_words_datas.at(i).get()->set_y_position(y_to_apply);

                // Check the offset
                if(-a_words.at(i).get()->bottom_offset() > datas()->max_last_line_bottom_offset){datas()->max_last_line_bottom_offset = -a_words.at(i).get()->bottom_offset();}
            }

            // Finish the result
            if(current_line_width > 0){a_lines_size.push_back(scls::Point_2D(current_line_width, line_height));}
            if(a_lines_words.size() > 0){a_lines_words.push_back(line_words);}
            max_width = std::max(current_line_width, max_width);
            int final_width = max_width;
            if(global_style().fixed_width() > 0 && global_style().fixed_width() > final_width){final_width = global_style().fixed_width();}
            total_height += line_height;

            // Set the final position
            int x_offset = 0;
            if(global_style().alignment_horizontal() == Alignment_Horizontal::H_Center){x_offset = (final_width / 2 - max_width / 2);}
            for(int i = 0;i<static_cast<int>(a_words.size());i++) {
                // Check the position
                a_words_datas.at(i).get()->set_x_position(a_words_datas.at(i).get()->x_position() + x_offset);
            }
        }
        else {
            // Get the size of the image
            bool broke_paragraph_before = true;
            std::vector<bool> broked_paragraph = std::vector<bool>(a_blocks.size(), false);
            int current_line_height = 0;
            unsigned int current_x = a_start_x;
            unsigned int current_y = 0;
            for(int i = 0;i<static_cast<int>(a_blocks.size());i++) {
                #define BREAK_PARAGRAPH current_x = 0;\
                current_line_height = std::max(current_line_height, static_cast<int>(global_style().font_size()));\
                current_y += current_line_height;\
                total_height += current_line_height;\
                if(current_line_width > max_width){max_width = current_line_width;}\
                current_line_height = 0;current_line_width = 0;
                #define BREAK_PARAGRAPH_AND_SET_Y current_x = 0;\
                current_line_height = std::max(current_line_height, static_cast<int>(global_style().font_size()));\
                current_y += current_line_height;\
                total_height += current_line_height;\
                a_blocks_datas.at(i).get()->set_y_position(current_y);\
                if(current_line_width > max_width){max_width = current_line_width;}\
                current_line_height = 0;current_line_width = 0;

                // Get the needed datas
                Text_Image_Block* needed_block = a_blocks.at(i).get();

                // Creates the image (if not created)
                broke_paragraph_before = broke_paragraph_before || !(balise_datas()== 0 || balise_datas()->name == std::string(""));
                int temp_current_line_width = current_line_width;
                if(!broke_paragraph_before){temp_current_line_width = 0;}
                needed_block->set_start_x(temp_current_line_width);
                scls::__Image_Base* word_image = needed_block->image();

                if(word_image == 0 || word_image->width() <= 0){broke_paragraph_before=true;BREAK_PARAGRAPH_AND_SET_Y;continue;}
                else if(needed_block->balise_datas() != 0 && needed_block->balise_datas()->is_break_line){BREAK_PARAGRAPH_AND_SET_Y;continue;}
                else if(!broke_paragraph_before) {BREAK_PARAGRAPH_AND_SET_Y;}

                // Check the max width and height
                int current_height = word_image->height();
                int current_width = word_image->width();
                current_line_height = std::max(current_line_height, current_height) + (needed_block->global_style().margin_bottom() - needed_block->datas()->max_last_line_bottom_offset);
                if(needed_block->paste_x() == 0){current_line_width = current_width;}
                else{current_line_width += current_width;if(max_width > 0 && current_line_width > max_width){BREAK_PARAGRAPH_AND_SET_Y;}}

                // Check the position
                int y_to_apply = current_y;
                a_blocks_datas.at(i).get()->set_y_position(y_to_apply);

                // Update the datas
                bool break_paragraph_after = a_blocks.at(i).get()->balise_datas() != 0 && (a_blocks.at(i).get()->balise_datas()->is_break_line || a_blocks.at(i).get()->balise_datas()->is_paragraph);
                broke_paragraph_before = break_paragraph_after;
                broked_paragraph[i] = broke_paragraph_before;
                if(break_paragraph_after) {BREAK_PARAGRAPH;}
                else if(a_blocks.at(i).get()->lines_size().size() > 0){
                    if(a_blocks.at(i).get()->lines_size().size() > 1) {
                        // Reset the line
                        current_line_width = 0;

                        for(int j = 0;j<static_cast<int>(a_blocks.at(i).get()->lines_size().size() - 1);j++) {
                            // Update the datas
                            current_line_height = a_blocks.at(i).get()->lines_size().at(j).y();
                            current_line_width = a_blocks.at(i).get()->lines_size().at(j).x();
                            current_y += current_line_height;
                            total_height += current_line_height;

                            // Reset the line
                            max_width = std::max(current_line_width, max_width);
                            current_line_width = 0;
                        }

                        // Finish the result
                        current_line_height = a_blocks.at(i).get()->lines_size().at(a_blocks.at(i).get()->lines_size().size() - 1).y();
                        current_line_width = a_blocks.at(i).get()->lines_size().at(static_cast<int>(a_blocks.at(i).get()->lines_size().size()) - 1).x();
                    }
                }
                #undef BREAK_PARAGRAPH
                #undef BREAK_PARAGRAPH_AND_SET_Y
            }
            total_height += current_line_height;
            if(current_line_width > max_width){max_width = current_line_width;}
            if(global_style().fixed_width() > 0 && max_width < global_style().fixed_width()){max_width = global_style().fixed_width();}

            // Set the position
            broke_paragraph_before = true;current_x = 0;current_y = 0;
            for(int i = 0;i<static_cast<int>(a_blocks.size());i++) {
                // Creates the image (if not created)
                scls::__Image_Base* word_image = a_blocks.at(i).get()->image();
                if(word_image == 0){continue;}

                // Check the max width and height
                int current_height = word_image->height();
                int current_width = word_image->width();

                // Pre-needed break line
                if(!broked_paragraph[i]) {current_x = 0;current_y += current_line_height;}

                // Check the position
                int current_line_width = current_width;
                if(a_blocks_datas.at(i).get()->alignment_horizontal() == scls::Alignment_Horizontal::H_Center){a_blocks_datas.at(i).get()->set_x_position((max_width / 2 - current_line_width / 2) + a_blocks.at(i).get()->paste_x());}
                else if(a_blocks_datas.at(i).get()->alignment_horizontal() == scls::Alignment_Horizontal::H_Left){a_blocks_datas.at(i).get()->set_x_position(a_blocks.at(i).get()->paste_x());}
                current_x += current_width;

                // Check the offset
                if(a_blocks.at(i).get()->datas()->max_last_line_bottom_offset > datas()->max_last_line_bottom_offset){datas()->max_last_line_bottom_offset = a_blocks.at(i).get()->datas()->max_last_line_bottom_offset;}

                // Update the datas
                if(a_blocks.at(i).get()->balise_datas() != 0 && (a_blocks.at(i).get()->balise_datas()->is_break_line || a_blocks.at(i).get()->balise_datas()->is_paragraph)) {
                    current_x = 0;
                    current_y += current_height;
                }
            }
        }

        // Update the cursor
        calculate_cursor_position();
    };

    // Removes a part of the text and returns the number of lines deleted
    int Text_Image_Block::remove_text(unsigned int size_to_delete) {
        /*int start_position = cursor_position_in_full_text();
        int deleted_line = 0;
        int position = line_number_at_position(start_position);
        if(position != -1) {
            // Modify the cursor
            set_cursor_position_in_plain_text(cursor_position_in_plain_text() - size_to_delete);
            size_to_delete = start_position - defined_balises()->first_plain_text_character_before_position_in_informatted_text(text().to_code_point(), start_position - size_to_delete);

            // Remove the needed text
            String global_text = String(a_datas.get()->content.get()->full_text());
            String deleted_text = global_text.substr(start_position - size_to_delete, size_to_delete);
            global_text = global_text.substr(0, start_position - size_to_delete) + global_text.substr(start_position, global_text.size() - start_position);
            set_text(global_text);
            // Remove the needed lines
            const int line_number_after = line_number_at_position(start_position);
            int line_number = line_number_after;
            deleted_line = deleted_text.count("</br>");
            if(a_lines[line_number] != 0) {a_lines[line_number]->set_modified(true);} line_number++;
            for(int i = 0;i<deleted_line;i++) {if(static_cast<int>(a_lines.size()) > line_number) a_lines.erase(a_lines.begin() + line_number);}
        } return deleted_line;//*/
        return 0;
    };

    // Resets the generation of lines
    void Text_Image_Block::reset_generation() {a_current_object = 0;a_lines_size.clear();a_datas.get()->max_width = 0;a_datas.get()->total_height = 0;}

    // Height of the block
    int Text_Image_Block::total_height() const {
        int image_height = a_datas.get()->total_height;
        if(image_height < a_datas.get()->global_style.font_size()){image_height = a_datas.get()->global_style.font_size();}
        image_height += a_datas.get()->global_style.border_bottom_width() + a_datas.get()->global_style.border_top_width() + a_datas.get()->max_last_line_bottom_offset;
        return image_height;
    }

    // Update the datas, without others modification
    void Text_Image_Block::update_datas() {
        // Get the good text
        XML_Text_Base* needed_content = content();
        a_blocks_datas.clear();a_words_datas.clear();

        if(needed_content->xml_balise_name() == std::string("math")) {a_math_datas = generate_maths(content_shared_ptr(), global_style());}
        else if(needed_content->only_text()) {
            // Get the needed words
            std::vector<std::string> needed_text = text().cut(" ", false, false);

            // Start the parsing with words
            for(int i = 0;i<static_cast<int>(needed_text.size());i++) {
                // Create the needed datas
                scls::Text_Style style = global_style().new_child();

                // Create the datas
                std::string current_text = format_string_as_plain_text(needed_text.at(i));
                std::shared_ptr<Word_Datas> current_datas = std::make_shared<Word_Datas>(current_text, style);
                a_words_datas.push_back(current_datas);

                // Add the space
                if(i != static_cast<int>(needed_text.size()) - 1){current_datas = std::make_shared<Word_Datas>(std::string(" "), style);a_words_datas.push_back(current_datas);}
            }
        }
        else {
            // Get the needed blocks
            std::vector<std::shared_ptr<XML_Text_Base>>& needed_blocks = needed_content->sub_texts();

            // Start the parsing with words
            for(int i = 0;i<static_cast<int>(needed_blocks.size());i++) {
                // Create the needed datas
                scls::Text_Style style = global_style().new_child();

                // Create the datas
                std::shared_ptr<Block_Datas> current_datas = std::make_shared<Block_Datas>(needed_blocks.at(i), style);
                a_blocks_datas.push_back(current_datas);
            }
        }
    };

    // Converts some well-known types into image
    std::shared_ptr<__Image_Base> string_to_image(std::string value, Text_Style style){Text_Image_Generator gen;return gen.image_shared_ptr(value, style);};
    std::shared_ptr<__Image_Base> to_image(std::string value, Text_Style style){Text_Image_Generator gen;return gen.image_shared_ptr(value, style);};
    std::shared_ptr<__Image_Base> to_image(std::string* value, Text_Style style){Text_Image_Generator gen;return gen.image_shared_ptr(*value, style);};
    std::shared_ptr<__Image_Base> to_image(std::string* value){Text_Style style;return to_image(value, style);};
    std::shared_ptr<__Image_Base> to_image(std::string value){Text_Style style;return to_image(&value, style);};
}
