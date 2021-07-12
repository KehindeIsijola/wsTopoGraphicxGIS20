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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/22/2009 3:10:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Components;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// OpacityEditor
		/// </summary>
		public ref class OpacityEditor : UITypeEditor
		{
			#pragma region Private Variables

		private:
			IWindowsFormsEditorService ^_dialogProvider;
			#pragma endregion

			#pragma region Constructors


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Edits the value by showing a slider control in the drop down.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
		public:
			virtual Object ^EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;

		private:
			void rs_ValueChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Sets the behavior to drop-down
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

			#pragma region Protected Methods


			#pragma endregion

		};
	}
}
