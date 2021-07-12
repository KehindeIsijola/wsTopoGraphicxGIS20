#pragma once

#include <string>
#include <vector>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/31/2009 9:59:36 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// FontFamilyNameEditor
		/// </summary>
		class FontFamilyNameEditor : public UITypeEditor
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
			virtual ~FontFamilyNameEditor()
			{
				delete _dialogProvider;
			}

			std::any EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void cmb_SelectedValueChanged(std::any sender, EventArgs *e);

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
			/// Overrides the ISDropDownResizable to allow this control to be adjusted.
			/// </summary>
			bool getIsDropDownResizable() const override;

	//		#endregion



		};
	}
}
