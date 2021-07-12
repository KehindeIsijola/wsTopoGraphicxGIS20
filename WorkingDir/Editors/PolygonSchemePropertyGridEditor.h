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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/1/2008 1:21:00 PM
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
		/// PropertyGridEditor
		/// </summary>
		class PolygonSchemePropertyGridEditor : public UITypeEditor
		{
		private:
			System::ComponentModel::ITypeDescriptorContext *_context;
			IPolygonScheme *_editCopy;
			IPolygonScheme *_original;


			/// <summary>
			/// This should launch an open file dialog instead of the usual thing.
			/// </summary>
			/// <param name="context">System.ComponentModel.ITypeDescriptorContext</param>
			/// <param name="provider">IServiceProvider</param>
			/// <param name="value">The object being displayed</param>
			/// <returns>A new version of the object if the dialog was ok.</returns>
		public:
			virtual ~PolygonSchemePropertyGridEditor()
			{
				delete _context;
				delete _editCopy;
				delete _original;
			}

			std::any EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value) override;

		private:
			void frm_AddItemClicked(std::any sender, EventArgs *e);

			void frm_ChangesApplied(std::any sender, EventArgs *e);

			/// <summary>
			/// Either allows the editor to work or else nips it in the butt
			/// </summary>
			/// <param name="context">System.ComponentModel.ITypeDescriptorContext</param>
			/// <returns>UITypeEditorEditStyle</returns>
		public:
			UITypeEditorEditStyle *GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context) override;




		};
	}
}
