#ifndef slic3r_GUI_DecorativePanel_hpp_
#define slic3r_GUI_DecorativePanel_hpp_

#include <wx/panel.h>

// A wxPanel used only as a rule, divider or spacer. It must never be a Tab stop:
// it has no name, no focus indicator and nothing to activate. A childless wxPanel
// accepts focus for itself, and wxNavigationEnabled's AcceptsFocusFromKeyboard()
// ignores DisableFocusFromKeyboard(), so the focus queries are overridden instead.
class DecorativePanel : public wxPanel
{
public:
    using wxPanel::wxPanel;

    bool AcceptsFocus() const override { return false; }
    bool AcceptsFocusRecursively() const override { return false; }
    bool AcceptsFocusFromKeyboard() const override { return false; }
};

#endif // !slic3r_GUI_DecorativePanel_hpp_
