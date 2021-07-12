#include "FontFamilyNameEditor.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		std::any FontFamilyNameEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{

			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			ListBox *cmb = new ListBox();
			std::vector<FontFamily*> fams = FontFamily::Families;
			cmb->SuspendLayout();
			for (auto fam : fams)
			{
				cmb->Items->Add(fam->Name);
			}
			cmb->SelectedValueChanged += new EventHandler(cmb_SelectedValueChanged);
			cmb->ResumeLayout();
			_dialogProvider->DropDownControl(cmb);
			std::wstring test = static_cast<std::wstring>(cmb->SelectedItem);
			return test;
		}

		void FontFamilyNameEditor::cmb_SelectedValueChanged(std::any sender, EventArgs *e)
		{
			_dialogProvider->CloseDropDown();

		}

		UITypeEditorEditStyle *FontFamilyNameEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool FontFamilyNameEditor::getIsDropDownResizable() const
		{
			return true;
		}
	}
}
