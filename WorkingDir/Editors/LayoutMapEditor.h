#pragma once

#include <any>

//********************************************************************************************************
// Product Name: MapWindow.Forms.LayoutScaleBarMapEditor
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
// The Original Code is MapWindow.dll version 6.0 
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************


using namespace MapWindow::Layout;
using namespace MapWindow::Layout::Elements;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// Layout Map Editor is a UIType Editor that allows selecting a new map
		/// </summary>
		class LayoutMapEditor : public UITypeEditor
		{
		private:
			IWindowsFormsEditorService *_dialogProvider;

	//		#region Methods

			/// <summary>
			/// Edits a value based on some user input which is collected from a character control.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
		public:
			virtual ~LayoutMapEditor()
			{
				delete _dialogProvider;
			}

			std::any EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void LbSelectedValueChanged(std::any sender, EventArgs *e);

			/// <summary>
			/// Gets the UITypeEditorEditStyle, which in this case is drop down.
			/// </summary>
			/// <param name="context"></param>
			/// <returns></returns>
		public:
			UITypeEditorEditStyle *GetEditStyle(ITypeDescriptorContext *context) override;

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Ensures that we can widen the drop-down without having to close the drop down,
			/// widen the control, and re-open it again.
			/// </summary>
			bool getIsDropDownResizable() const override;

	//		#endregion
		};
	}
}
