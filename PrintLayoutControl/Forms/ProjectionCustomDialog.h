#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core assembly for the TopoGraphicxGIS 6.0 distribution.
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specific language governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2009 1:06:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		/// <summary>
		/// ProjectionCustomDialog
		/// </summary>
		public ref class ProjectionCustomDialog : System::Windows::Forms::Form
		{
			#pragma region Events

			/// <summary>
			/// Occurs whenever the apply changes button is clicked, or else when the ok button is clicked.
			/// </summary>
		public:
			event EventHandler ^ChangesApplied;

			#pragma endregion

		private:
			Panel ^panel1;
			Button ^btnApply;
			Button ^btnCancel;
			Button ^cmdOk;
			Label ^label1;
			ComboBox ^cmbTransform;
			Components::DoubleBox ^dbFalseEasting;
			Components::DoubleBox ^dbFalseNorthing;
			Components::DoubleBox ^dbCentralMeridian;
			Components::DoubleBox ^dbLatitudeOfOrigin;
			Components::DoubleBox ^dbScaleFactor;
			Components::DoubleBox ^dbLat1;
			Components::DoubleBox ^dbLat2;
			ComboBox ^comboBox1;
			Label ^label2;
			Components::DoubleBox ^dbZone;
			CheckBox ^chkSouth;
			GroupBox ^grpGeographic;
			Label ^label3;
			ComboBox ^cmbMeridian;
			Components::DoubleBox ^dbMeridian;
			ProjectionInfo ^_selectedProjectionInfo = gcnew ProjectionInfo();
			ComboBox ^cmbDatums;
			Label ^label4;
			ComboBox ^cmbEllipsoid;
			Label ^label5;
			RadioButton ^radGridShift;
			RadioButton ^rad7;
			RadioButton ^rad3;
			TopoGraphicxGIS::Components::DoubleBox ^dbA;
			RadioButton ^radWGS84;
			TopoGraphicxGIS::Components::DoubleBox ^dbB;

			#pragma region Private Variables





			#pragma endregion


			#pragma region Windows Form Designer generated code

			/// <summary>
			/// Required designer variable.
			/// </summary>
		protected:
			initonly System::ComponentModel::IContainer ^components;


			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~ProjectionCustomDialog()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ProjectionCustomDialog()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CollectionPropertyGrid
			/// </summary>
		public:
			ProjectionCustomDialog();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// gets or sets the selected projection info
			/// </summary>
			property ProjectionInfo ^SelectedProjectionInfo
			{
				ProjectionInfo ^get();
				void set(ProjectionInfo ^value);
			}

			#pragma endregion

			#pragma region Events

			#pragma endregion

			#pragma region Event Handlers

		private:
			void btnApply_Click(Object ^sender, EventArgs ^e);

			void btnCancel_Click(Object ^sender, EventArgs ^e);


			void cmdOk_Click(Object ^sender, EventArgs ^e);



			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the ChangesApplied event
			/// </summary>
		protected:
			virtual void OnApplyChanges();

			#pragma endregion

		private:
			void ProjectionCustomDialog_Load(Object ^sender, EventArgs ^e);

			void cmbDatums_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbEllipsoid_SelectedIndexChanged(Object ^sender, EventArgs ^e);

			void cmbMeridian_SelectedIndexChanged(Object ^sender, EventArgs ^e);









		};
	}
}
