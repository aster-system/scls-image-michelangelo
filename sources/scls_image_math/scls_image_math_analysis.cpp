//******************
//
// scls_image_math_analysis.cpp
//
//******************
// Presentation :
//
// SCLS is a project containing base functions for C++.
// It can also be use in any projects.
//
// The Math "Carl" part represents the mathematical part of SCLS.
// It is named after one one of the greatest mathematician of all times, Carl Freiderich Gauss.
//
// This file contains the source code of "scls_image_math_analysis.h".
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

// Include SCLS Image bigger header
#include "../../scls_image_directory/scls_image_math/scls_image_math_analysis.h"

namespace scls {
    // Draws the graph of a function
    void draw_function_graph(Image img, Extendable_Formula_Base* f, Plane_Base* b){draw_function_graph(img, f, b, b->canonical_x_to_base_x(-1), b->canonical_x_to_base_x(img.width()));}
    void draw_function_graph(Image img, Extendable_Formula_Base* f, Plane_Base* b, double start_x, double end_x){draw_function_graph(img, f, b, Color(255, 0, 0), start_x, end_x);}
    void draw_function_graph(Image img, Extendable_Formula_Base* f, Plane_Base* b, Color color, double start_x, double end_x) {
    	scls::Point_2D last_point = scls::Point_2D(-1, 0);
    	double needed_x = 0;
        for(int j = 0;j<img.width();j++){
        	needed_x = b->canonical_x_to_base_x(j);std::cout << "A " << needed_x << " " << f->replace_unknowns("x", needed_x)->value_to_double() << std::endl;
            scls::Point_2D current_point = scls::Point_2D(j, img.height() - b->base_y_to_canonical_y(f->replace_unknowns("x", needed_x).get()->value_to_double()));
            if(needed_x < end_x) {
                if(last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    img.draw_line(last_point.x(), last_point.y(), current_point.x(), current_point.y(), color, 5);
                }
            }
            else{break;}
            last_point = current_point;
        }
    }
    void draw_function_graph(Image img, std::string f, Plane_Base* b, Color graph_color){draw_function_graph(img, string_to_algebra_element<Formula_Base_Template<Double>>(f).get(), b, graph_color, b->canonical_x_to_base_x(-1), b->canonical_x_to_base_x(img.width()));}
    void draw_function_graph(Image img, std::string f, Plane_Base* b){draw_function_graph(img, string_to_algebra_element<Formula_Base_Template<Double>>(f).get(), b, scls::Color(255, 0, 0), b->canonical_x_to_base_x(-1), b->canonical_x_to_base_x(img.width()));}
    void draw_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b){draw_function_graph(img, f, b, scls::Color(255, 0, 0), b->canonical_x_to_base_x(-1), b->canonical_x_to_base_x(img.width()));}
    void draw_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b, Color graph_color){draw_function_graph(img, f, b, graph_color, b->canonical_x_to_base_x(-1), b->canonical_x_to_base_x(img.width()));}
    void draw_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b, scls::Color graph_color, double start_x, double end_x) {draw_function_graph(img, f, b, graph_color, start_x, end_x, 16);}
    void draw_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b, scls::Color graph_color, double start_x, double end_x, double line_width) {
    	// Assert
    	if(start_x == end_x){
            // Only one point
            int pos = b->base_x_to_canonical_x(start_x);Double current_pos = Double(start_x);
            scls::Point_2D current_point = scls::Point_2D(pos, img.height() - round(b->base_y_to_canonical_y(f->replace_unknowns_formula("x", &current_pos).get()->value_to_double())));
            img.fill_circle(current_point.x(), current_point.y(), line_width, line_width, graph_color);
            return;
    	}

    	scls::Point_2D last_point = scls::Point_2D(-1, 0);
    	double needed_x = 0;
    	std::vector<scls::Point_2D> used_points;
        for(int j = 0;j<img.width();j++){
        	needed_x = b->canonical_x_to_base_x(j);Double current_pos = Double(needed_x);
            scls::Point_2D current_point = scls::Point_2D(j, img.height() - round(b->base_y_to_canonical_y(f->replace_unknowns_formula("x", &current_pos).get()->value_to_double())));
            used_points.push_back(current_point);
            if(needed_x < end_x) {
                if(needed_x >= start_x && last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    if(j % 10 == 0 || true) img.draw_line(last_point.x(), last_point.y(), current_point.x(), current_point.y(), graph_color, line_width);
                    //else img.draw_line(last_point.x(), last_point.y(), current_point.x(), current_point.y(), scls::Color(0, 0, 0), line_width);
                }
            }
            else{break;}
            last_point = current_point;
        }

        /*while(!used_points.empty()){
            img.set_pixel(used_points.at(0).x(), used_points.at(0).y(), scls::Color(0, 0, 0));
            used_points.erase(used_points.begin());
        }//*/
    }

    // Draw a Darboux integral
    void draw_function_integral_darboux_sub(Image img, Formula_Base* f, Plane_Base* b, double start_x, double end_x, int parts) {
        scls::Fraction pi_temp = scls::Fraction(31415, 10000);
        //Math_Environment::Relation_Module m = Math_Environment::Relation_Module(pi_temp);

        // Step
        double step = (end_x - start_x) / static_cast<double>(parts);

        // Datas for the drawing
        Color fill_color_top = Color(0, 0, 255);
        Color fill_color_bottom = Color(0, 255, 0);
        end_x = b->base_x_to_canonical_x(end_x);
        start_x = b->base_x_to_canonical_x(start_x);
        step *= b->width_unit_in_canonical_base();

        scls::Point_2D last_point = scls::Point_2D(0, 0);
        double current_x = start_x;double needed_x = 0;
        double zero_position_y = b->base_y_to_canonical_y(0);
        for(int i = 0;i<parts;++i){
            double j = current_x;needed_x = b->canonical_x_to_base_x(std::floor(j));
            scls::Point_2D current_point = scls::Point_2D(j, img.height() - b->base_y_to_canonical_y(f->replace_unknowns("x", needed_x).get()->value<scls::Fraction>()->to_double()));
            if(j < end_x) {
                if(last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    double rect_width = step;if(current_x + step > std::floor(current_x) + step){rect_width++;}
                    if(zero_position_y < current_point.y()) {img.fill_rect(j, zero_position_y, rect_width, current_point.y() - zero_position_y, fill_color_bottom);}
                    else{img.fill_rect(j, current_point.y(), rect_width, zero_position_y - current_point.y(), fill_color_top);}
                }
            }
            else{break;}
            last_point = current_point;
            current_x += step;
        }
    }
    void draw_function_integral_darboux_sup(Image img, Formula_Base* f, Plane_Base* b, double start_x, double end_x, int parts) {
        scls::Fraction pi_temp = scls::Fraction(31415, 10000);
        //Math_Environment::Relation_Module m = Math_Environment::Relation_Module(pi_temp);

        // Step
        double step = (end_x - start_x) / static_cast<double>(parts);

        // Datas for the drawing
        Color fill_color_top = Color(0, 0, 255);
        Color fill_color_bottom = Color(0, 255, 0);
        end_x = b->base_x_to_canonical_x(end_x);
        start_x = b->base_x_to_canonical_x(start_x);
        step *= b->width_unit_in_canonical_base();

        scls::Point_2D last_point = scls::Point_2D(0, 0);
        double current_x = start_x;double needed_x = 0;
        double zero_position_y = b->base_y_to_canonical_y(0);
        for(int i = 0;i<parts;++i){
            double j = current_x;needed_x = b->canonical_x_to_base_x(std::floor(j + step));
            scls::Point_2D current_point = scls::Point_2D(j, img.height() - b->base_y_to_canonical_y(f->replace_unknowns("x", needed_x).get()->value<scls::Fraction>()->to_double()));
            if(j < end_x) {
                if(last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    double rect_width = step;if(current_x + step > std::floor(current_x) + step){rect_width++;}
                    if(zero_position_y < current_point.y()) {img.fill_rect(j, zero_position_y, rect_width, current_point.y() - zero_position_y, fill_color_bottom);}
                    else{img.fill_rect(j, current_point.y(), rect_width, zero_position_y - current_point.y(), fill_color_top);}
                }
            }
            else{break;}
            last_point = current_point;
            current_x += step;
        }
    }

    // Draw a Riemann integral
    void draw_function_integral_riemann(Image img, Formula_Base_Field* f, Plane_Base* b, double start_x, double end_x, double step) {
        scls::Fraction pi_temp = scls::Fraction(31415, 10000);
        //Math_Environment::Relation_Module m = Math_Environment::Relation_Module(pi_temp);

        // Datas for the drawing
        double border_width = 2;
        Color border_color = Color(0, 0, 0);
        Color fill_color_top = Color(0, 0, 255);
        Color fill_color_bottom = Color(0, 255, 0);
        step *= b->width_unit_in_canonical_base();
        end_x = b->base_x_to_canonical_x(end_x);
        start_x = b->base_x_to_canonical_x(start_x);

        scls::Point_2D last_point = scls::Point_2D(0, 0);
        double zero_position_y = b->base_y_to_canonical_y(0);
        for(int j = start_x;j<img.width();j+=step){
            Double needed_x = b->canonical_x_to_base_x(j + step / 2.0);
            scls::Point_2D current_point = scls::Point_2D(j, img.height() - b->base_y_to_canonical_y(f->replace_unknowns_formula("x", &needed_x).get()->value_to_double()));
            if(j < end_x) {
                if(last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    //if(border_width != 0){img.fill_rect(j, current_point.y(), step, (zero_position_y - current_point.y()), border_color);}
                    //if(zero_position_y < current_point.y()) {img.fill_rect(j + border_width, current_point.y() + border_width, step - border_width * 2, (zero_position_y - current_point.y()) - border_width * 2, fill_color_bottom);}
                    //else{img.fill_rect(j + border_width, current_point.y() + border_width, step - border_width * 2, (zero_position_y - current_point.y()) - border_width * 2, fill_color_top);}

                    if(zero_position_y < current_point.y()) {
                        if(border_width != 0){img.fill_rect(j, zero_position_y, step, current_point.y() - zero_position_y, border_color);}
                        if(step > border_width * 2.0 && (current_point.y() - zero_position_y) > border_width * 2.0){img.fill_rect(j + border_width, zero_position_y + border_width, step - border_width * 2.0, (current_point.y() - zero_position_y) - border_width * 2.0, fill_color_bottom);}
                    }
                    else{
                        if(border_width != 0){img.fill_rect(j, current_point.y(), step, (zero_position_y - current_point.y()), border_color);}
                        if(step > border_width * 2.0 && (zero_position_y - current_point.y()) > border_width * 2.0){img.fill_rect(j + border_width, current_point.y() + border_width, step - border_width * 2.0, (zero_position_y - current_point.y()) - border_width * 2.0, fill_color_top);}
                    }
                }
            }
            else{break;}
            last_point = current_point;
        }
    }

    // Draw a function secant / tangent
    void draw_line_entirely(Image img, double x_1, double y_1, double x_2, double y_2, Color color, int line_width) {
        // Switch if necessary
        if(x_1 > x_2){double temp = x_1;x_1 = x_2;x_2=temp;temp = y_1;y_1 = y_2;y_2=temp;}
        double dir = (y_2 - y_1) / (x_2 - x_1);

        // Left part
        double y_left_segment = (img.height() - y_1) + line_width;
        double left_segment = x_1 + (y_left_segment / dir);
        y_left_segment = img.height();

        // Right part
        double y_right_segment = y_2 + line_width;
        double right_segment = x_2 - (y_right_segment / dir);
        y_right_segment = 0;

        img.draw_line(left_segment, y_left_segment, right_segment, y_right_segment, color, line_width);
    }
    void draw_function_secant(Image img, Formula_Base* f, Plane_Base* b, double point_1, double point_2) {
        double needed_x_1 = b->base_x_to_canonical_x(point_1);
        double needed_x_2 = b->base_x_to_canonical_x(point_2);

        double value_1 = f->replace_unknowns("x", point_1).get()->value<scls::Fraction>()->to_double();
        double value_2 = f->replace_unknowns("x", point_2).get()->value<scls::Fraction>()->to_double();
        double needed_y_1 = img.height() - b->base_y_to_canonical_y(value_1);
        double needed_y_2 = img.height() - b->base_y_to_canonical_y(value_2);

        draw_line_entirely(img, needed_x_1, needed_y_1, needed_x_2, needed_y_2, scls::Color(255, 0, 0), 5);
    }
    void draw_function_tangent(Image img, Formula_Base* f, Plane_Base* b, double point) {
        draw_function_secant(img, f, b, point, point + 0.1);
    }

    // Fill the graph of a function
    void fill_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b, double start_x, double end_x) {fill_function_graph(img, f, b, start_x, end_x, 5);}
    void fill_function_graph(Image img, Formula_Base_Field* f, Plane_Base* b, double start_x, double end_x, double function_width) {
        scls::Fraction pi_temp = scls::Fraction(31415, 10000);
        //Math_Environment::Relation_Module m = Math_Environment::Relation_Module(pi_temp);

        // Datas for the drawing
        Color fill_color_top = Color(0, 0, 255);
        Color fill_color_bottom = Color(0, 255, 0);
        bool draw_line = false;

        scls::Point_2D last_point = scls::Point_2D(-1, 0);
        Double needed_x = 0;
        double zero_position_y = b->base_y_to_canonical_y(0);
        for(int j = 0;j<img.width();j++){
            needed_x = b->canonical_x_to_base_x(j);
            if(needed_x < start_x){continue;}

            scls::Point_2D current_point = scls::Point_2D(j, img.height() - b->base_y_to_canonical_y(f->replace_unknowns_formula("x", &needed_x).get()->value_to_double()));
            if(needed_x < end_x) {
                if(last_point.x() != -1 && !((last_point.y() < 0 && current_point.y() > img.height()) || (last_point.y() > img.height() && current_point.y() < 0))){
                    if(draw_line){img.draw_line(last_point.x(), last_point.y(), current_point.x(), current_point.y(), scls::Color(255, 0, 0), function_width);}

                    if(zero_position_y < current_point.y()) {img.fill_rect(j, zero_position_y, 1, current_point.y() - zero_position_y, fill_color_bottom);}
                    else{img.fill_rect(j, current_point.y(), 1, zero_position_y - current_point.y(), fill_color_top);}
                }
            }
            else{break;}
            last_point = current_point;
        }
    }
}
