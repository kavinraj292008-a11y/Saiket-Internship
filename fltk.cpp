#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Output.H>
#include <FL/Fl_Button.H>
#include <string>
#include <sstream>

// Global pointer for the calculator display screen
Fl_Output* display = nullptr;

// State variables to track calculation
std::string current_input = "";
double first_operand = 0.0;
char pending_operator = 0;
bool clear_on_next_digit = false;

// Callback function for all button clicks
void button_cb(Fl_Widget* widget, void* data) {
    std::string label = widget->label();

    if (label >= "0" && label <= "9") {
        // If a calculation just finished, start fresh
        if (clear_on_next_digit) {
            current_input = "";
            clear_on_next_digit = false;
        }
        current_input += label;
        display->value(current_input.c_str());
    } 
    else if (label == "+" || label == "-" || label == "*" || label == "/") {
        if (!current_input.empty()) {
            first_operand = std::stod(current_input);
            pending_operator = label[0];
            current_input = ""; // Clear for the next operand
        }
    } 
    else if (label == "=") {
        if (!current_input.empty() && pending_operator != 0) {
            double second_operand = std::stod(current_input);
            double result = 0.0;
            bool division_by_zero = false;

            switch (pending_operator) {
                case '+': result = first_operand + second_operand; break;
                case '-': result = first_operand - second_operand; break;
                case '*': result = first_operand * second_operand; break;
                case '/': 
                    if (second_operand != 0.0) {
                        result = first_operand / second_operand; 
                    } else {
                        division_by_zero = true;
                    }
                    break;
            }

            if (division_by_zero) {
                display->value("Error: Div by 0");
                current_input = "";
            } else {
                // Format the result nicely
                std::ostringstream ss;
                ss << result;
                current_input = ss.str();
                display->value(current_input.c_str());
            }
            
            pending_operator = 0;
            clear_on_next_digit = true;
        }
    } 
    else if (label == "C") {
        // Clear all state
        current_input = "";
        first_operand = 0.0;
        pending_operator = 0;
        clear_on_next_digit = false;
        display->value("0");
    }
}

int main(int argc, char **argv) {
    // Create the main window (Width: 260, Height: 340)
    Fl_Window* window = new Fl_Window(260, 340, "C++ Calculator");

    // Create the text display bar
    display = new Fl_Output(20, 20, 220, 40);
    display->textsize(20);
    display->value("0");
    display->align(FL_ALIGN_RIGHT);

    // Layout configuration for the buttons
    const int btn_w = 50;  // Button Width
    const int btn_h = 50;  // Button Height
    const int x_start = 20;
    const int y_start = 80;
    const int spacing = 6;

    // Grid layout matrix representation
    const char* layout[5][4] = {
        {"C", "", "", "/"},
        {"7", "8", "9", "*"},
        {"4", "5", "6", "-"},
        {"1", "2", "3", "+"},
        {"0", "", "", "="}
    };

    // Dynamically build the UI based on the layout matrix
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 4; c++) {
            const char* label = layout[r][c];
            if (std::string(label).empty()) continue;

            int x = x_start + c * (btn_w + spacing);
            int y = y_start + r * (btn_h + spacing);
            int w = btn_w;
            int h = btn_h;

            // Make the '0' and '=' buttons wider to fill gaps naturally
            if (std::string(label) == "0") w = (btn_w * 3) + (spacing * 2);
            if (std::string(label) == "C") w = (btn_w * 3) + (spacing * 2);

            Fl_Button* btn = new Fl_Button(x, y, w, h, label);
            btn->labelsize(18);
            btn->callback(button_cb);
        }
    }

    window->end();
    window->show(argc, argv);
    return Fl::run();
}