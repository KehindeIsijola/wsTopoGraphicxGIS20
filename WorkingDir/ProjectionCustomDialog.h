#pragma once

#include <string>
#include <vector>
#include <any>
#include "tangible_event.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2009 1:06:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace MapWindow::Projections;
namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// ProjectionCustomDialog
		/// </summary>
		class ProjectionCustomDialog : public System::Windows::Forms::Form
		{
	//		#region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			TangibleEvent<EventHandler> *ChangesApplied = new TangibleEvent<EventHandler>();

	//		#endregion

		private:
			Panel *panel1;
			Button *btnApply;
			Button *btnCancel;
			Button *cmdOk;
			Label *label1;
			ComboBox *cmbTransform;
			Components::DoubleBox *dbFalseEasting;
			Components::DoubleBox *dbFalseNorthing;
			Components::DoubleBox *dbCentralMeridian;
			Components::DoubleBox *dbLatitudeOfOrigin;
			Components::DoubleBox *dbScaleFactor;
			Components::DoubleBox *dbLat1;
			Components::DoubleBox *dbLat2;
			ComboBox *comboBox1;
			Label *label2;
			Components::DoubleBox *dbZone;
			CheckBox *chkSouth;
			GroupBox *grpGeographic;
			Label *label3;
			ComboBox *cmbMeridian;
			Components::DoubleBox *dbMeridian;
			ProjectionInfo *_selectedProjectionInfo = new ProjectionInfo();
			ComboBox *cmbDatums;
			Label *label4;
			ComboBox *cmbEllipsoid;
			Label *label5;
			RadioButton *radGridShift;
			RadioButton *rad7;
			RadioButton *rad3;
			MapWindow::Components::DoubleBox *dbA;
			RadioButton *radWGS84;
			MapWindow::Components::DoubleBox *dbB;

	//		#region Private Variables





	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
		protected:
			System::ComponentModel::IContainer *const components;


			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~ProjectionCustomDialog()
			{
				this->Dispose(true);

				delete panel1;
				delete btnApply;
				delete btnCancel;
				delete cmdOk;
				delete label1;
				delete cmbTransform;
				delete dbFalseEasting;
				delete dbFalseNorthing;
				delete dbCentralMeridian;
				delete dbLatitudeOfOrigin;
				delete dbScaleFactor;
				delete dbLat1;
				delete dbLat2;
				delete comboBox1;
				delete label2;
				delete dbZone;
				delete chkSouth;
				delete grpGeographic;
				delete label3;
				delete cmbMeridian;
				delete dbMeridian;
				delete _selectedProjectionInfo;
				delete cmbDatums;
				delete label4;
				delete cmbEllipsoid;
				delete label5;
				delete radGridShift;
				delete rad7;
				delete rad3;
				delete dbA;
				delete radWGS84;
				delete dbB;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			ProjectionCustomDialog();

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

			/// <summary>
			/// gets or sets the selected projection info
			/// </summary>
			ProjectionInfo *getSelectedProjectionInfo() const;
			void setSelectedProjectionInfo(ProjectionInfo *value);

	//		#endregion

	//		#region Events

	//		#endregion

	//		#region Event Handlers

		private:
			void btnApply_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);


			void cmdOk_Click(std::any sender, EventArgs *e);



	//		#endregion

	//		#region Protected Methods


			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

	//		#endregion

		private:
			void ProjectionCustomDialog_Load(std::any sender, EventArgs *e);

			void cmbDatums_SelectedIndexChanged(std::any sender, EventArgs *e);

			void cmbEllipsoid_SelectedIndexChanged(std::any sender, EventArgs *e);

			void cmbMeridian_SelectedIndexChanged(std::any sender, EventArgs *e);









		};
	}
}
