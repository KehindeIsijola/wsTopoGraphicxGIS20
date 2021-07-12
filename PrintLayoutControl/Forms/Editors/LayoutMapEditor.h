#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Forms.LayoutScaleBarMapEditor
// Description:  Used to select which map layout elements link to
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll version 6.0 
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************


using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace System::Windows::Forms;
//using namespace TopoGraphicxGIS::Layout;
//using namespace TopoGraphicxGIS::Layout::Elements;

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// Layout Map Editor is a UIType Editor that allows selecting a new map
		/// </summary>
		public ref class LayoutMapEditor : UITypeEditor
		{
		private:
			IWindowsFormsEditorService ^_dialogProvider;

			#pragma region Methods

			/// <summary>
			/// Edits a value based on some user input which is collected from a character control.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
		public:
			virtual Object ^EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;
            
		private:
			void AnonymousMethod1(Object ^o);

			void LbSelectedValueChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Gets the UITypeEditorEditStyle, which in this case is drop down.
			/// </summary>
			/// <param name="context"></param>
			/// <returns></returns>
		public:
			virtual UITypeEditorEditStyle GetEditStyle(ITypeDescriptorContext ^context) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Ensures that we can widen the drop-down without having to close the drop down,
			/// widen the control, and re-open it again.
			/// </summary>
			property bool IsDropDownResizable
			{
				virtual bool get() override;
			}

			#pragma endregion
		};
	}
}
