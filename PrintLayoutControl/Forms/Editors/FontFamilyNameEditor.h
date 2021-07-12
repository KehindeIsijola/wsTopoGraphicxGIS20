#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/31/2009 9:59:36 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// FontFamilyNameEditor
		/// </summary>
		public ref class FontFamilyNameEditor : UITypeEditor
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
			void cmb_SelectedValueChanged(Object ^sender, EventArgs ^e);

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
			/// Overrides the ISDropDownResizable to allow this control to be adjusted.
			/// </summary>
			property bool IsDropDownResizable
			{
				virtual bool get() override;
			}

			#pragma endregion



		};
	}
}
