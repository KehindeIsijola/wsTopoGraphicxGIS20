#include "ExpressionEditor.h"
#include "../SQLExpressionDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		ExpressionEditor::ExpressionEditor()
		{

		}

		std::any ExpressionEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_context = context;


			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			SQLExpressionDialog *dlgExpression = new SQLExpressionDialog();
			std::wstring original = std::any_cast<std::wstring>(value);
			dlgExpression->setExpression(std::any_cast<std::wstring>(value));

			// Try to find the table
			IFeatureCategory *category = dynamic_cast<IFeatureCategory*>(context->Instance);
			if (category != nullptr)
			{
				IFeatureScheme *scheme = dynamic_cast<IFeatureScheme*>(category->GetParentItem());
				if (scheme != nullptr)
				{
					IFeatureLayer *layer = dynamic_cast<IFeatureLayer*>(scheme->GetParentItem());
					if (layer != nullptr)
					{
						dlgExpression->setTable(layer->DataSet.DataTable);
					}
				}
				else
				{
					IFeatureLayer *layer = dynamic_cast<IFeatureLayer*>(category->GetParentItem());
					if (layer != nullptr)
					{
						dlgExpression->setTable(layer->DataSet.DataTable);
					}
				}
			}

			dlgExpression->ChangesApplied->addListener(L"dlgExpression_ChangesApplied", [&] (std::any sender, System::EventArgs e) {dlgExpression_ChangesApplied(sender, e);});
			if (dialogProvider->ShowDialog(dlgExpression) != System::Windows::Forms::DialogResult::OK)
			{
				return original;
			}
			else
			{
				return dlgExpression->getExpression();
			}

		}

		void ExpressionEditor::dlgExpression_ChangesApplied(std::any sender, EventArgs *e)
		{
			SQLExpressionDialog *dlg = dynamic_cast<SQLExpressionDialog*>(sender);
			if (dlg != nullptr)
			{
				std::wstring exp = dlg->getExpression();
				_context->PropertyDescriptor->SetValue(_context->Instance, exp);
			}

		}

		UITypeEditorEditStyle *ExpressionEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
