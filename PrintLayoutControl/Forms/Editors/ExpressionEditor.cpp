#include "ExpressionEditor.h"
#include "../SQLExpressionDialog.h"

using namespace System;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		ExpressionEditor::ExpressionEditor()
		{

		}

		Object ^ExpressionEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_context = context;


			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			SQLExpressionDialog ^dlgExpression = gcnew SQLExpressionDialog();
			String ^original = safe_cast<String^>(value);
			dlgExpression->Expression = safe_cast<String^>(value);

			// Try to find the table
			IFeatureCategory ^category = dynamic_cast<IFeatureCategory^>(context->Instance);
			if (category != nullptr)
			{
				IFeatureScheme ^scheme = dynamic_cast<IFeatureScheme^>(category->GetParentItem());
				if (scheme != nullptr)
				{
					IFeatureLayer ^layer = dynamic_cast<IFeatureLayer^>(scheme->GetParentItem());
					if (layer != nullptr)
					{
						dlgExpression->Table = layer->DataSet->DataTable;
					}
				}
				else
				{
					IFeatureLayer ^layer = dynamic_cast<IFeatureLayer^>(category->GetParentItem());
					if (layer != nullptr)
					{
						dlgExpression->Table = layer->DataSet->DataTable;
					}
				}
			}

			dlgExpression->ChangesApplied += gcnew System::EventHandler(this, &ExpressionEditor::dlgExpression_ChangesApplied);
			if (dialogProvider->ShowDialog(dlgExpression) != System::Windows::Forms::DialogResult::OK)
			{
				return original;
			}
			else
			{
				return dlgExpression->Expression;
			}

		}

		void ExpressionEditor::dlgExpression_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			SQLExpressionDialog ^dlg = dynamic_cast<SQLExpressionDialog^>(sender);
			if (dlg != nullptr)
			{
				String ^exp = dlg->Expression;
				_context->PropertyDescriptor->SetValue(_context->Instance, exp);
			}

		}

		UITypeEditorEditStyle ExpressionEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
