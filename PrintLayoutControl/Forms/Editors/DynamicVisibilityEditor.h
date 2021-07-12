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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/27/2009 5:08:52 PM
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
		/// DynamicVisibilityEditor
		/// </summary>
		public ref class DynamicVisibilityEditor : UITypeEditor
		{
			#pragma region Private Variables

		private:
			ILayer ^_layer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DynamicVisibilityEditor
			/// </summary>
		public:
			DynamicVisibilityEditor();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Display a drop down when editing instead of the normal control, and allow the user to "grab" a 
			/// new dynamic visibility extent.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
			virtual Object ^EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value) override;

			/// <summary>
			/// Indicate that we should use a drop-down for controlling dynamic visibility.
			/// </summary>
			/// <param name="context"></param>
			/// <returns></returns>
			virtual UITypeEditorEditStyle GetEditStyle(ITypeDescriptorContext ^context) override;

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
