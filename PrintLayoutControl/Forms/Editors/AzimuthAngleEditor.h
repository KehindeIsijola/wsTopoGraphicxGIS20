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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/7/2009 2:14:56 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// CharacterCodeEditor
		/// </summary>
		public ref class AzimuthAngleEditor : UITypeEditor
		{
		private:
			IWindowsFormsEditorService ^_dialogProvider;

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CharacterCodeEditor
			/// </summary>
		public:
			AzimuthAngleEditor();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Edits a value based on some user input which is collected from a character control.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			virtual Object ^EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;

		private:
			void ac_AngleChosen(Object ^sender, EventArgs ^e);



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
