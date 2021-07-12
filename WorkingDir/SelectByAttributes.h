#pragma once

#include <string>
#include <vector>
#include <any>

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core assembly for the MapWindow 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 9:45:17 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// SelectByAttributes
		/// </summary>
		class SelectByAttributes : public System::Windows::Forms::Form
		{
		private:
			Label *lblLayer;
			ComboBox *cmbLayers;
			Label *lblMethod;
			ComboBox *cmbMethod;
			Button *btnOk;
			Button *btnApply;

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

			IFrame *_mapFrame;
			ToolTip *ttHelp;
			Button *btnClose;
			SQLQueryControl *sqlQueryControl1;
			IFeatureLayer *_activeLayer;

	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~SelectByAttributes()
			{
				this->Dispose(true);

				delete lblLayer;
				delete cmbLayers;
				delete lblMethod;
				delete cmbMethod;
				delete btnOk;
				delete btnApply;
				delete components;
				delete _mapFrame;
				delete ttHelp;
				delete btnClose;
				delete sqlQueryControl1;
				delete _activeLayer;
			}

		private:
			void InitializeComponent();


	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of SelectByAttributes
			/// </summary>
		public:
			SelectByAttributes();

			/// <summary>
			/// Creates a new instance of SelectByAttributes
			/// </summary>
			/// <param name="mapFrame">the MapFrame containing the layers</param>
			SelectByAttributes(IFrame *mapFrame);

		private:
			void Configure();


	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Gets or sets the map frame to use for this control
			/// </summary>
		public:
			IFrame *getMapFrame() const;
			void setMapFrame(IFrame *value);

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

	//		#endregion

	//		#region Private Functions

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void Dispose(bool disposing);

	//		#endregion

			void cmbLayers_SelectedIndexChanged(std::any sender, EventArgs *e);

			void btnApply_Click(std::any sender, EventArgs *e);

			void ApplyFilter();


			ModifySelectionModes *GetSelectMode();

			void btnOk_Click(std::any sender, EventArgs *e);

			void btnClose_Click(std::any sender, EventArgs *e);










		};
	}
}
