#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/22/2009 3:10:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// OpacityEditor
		/// </summary>
		class OpacityEditor : public UITypeEditor
		{
	//		#region Private Variables

		private:
			IWindowsFormsEditorService *_dialogProvider;
	//		#endregion

	//		#region Constructors


	//		#endregion

	//		#region Methods

			/// <summary>
			/// Edits the value by showing a slider control in the drop down.
			/// </summary>
			/// <param name="context"></param>
			/// <param name="provider"></param>
			/// <param name="value"></param>
			/// <returns></returns>
		public:
			virtual ~OpacityEditor()
			{
				delete _dialogProvider;
			}

			std::any EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void rs_ValueChanged(std::any sender, EventArgs *e);

			/// <summary>
			/// Sets the behavior to drop-down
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

	//		#region Protected Methods


	//		#endregion

		};
	}
}
