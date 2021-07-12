#pragma once

#include <string>
#include <any>
#include "tangible_filesystem.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/5/2009 12:49:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// ExportFeature
		/// </summary>
		class ExportFeature : public System::Windows::Forms::Form
		{
		private:
			ComboBox *cmbFeatureSpecification;
			Label *label1;
			Label *label2;
			TextBox *txtOutput;
			Button *btnBrowse;
			Button *btnCancel;
			Button *btnOK;

	//		#region Private Variables

			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;



	//		#endregion


	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~ExportFeature()
			{
				this->Dispose(true);

				delete cmbFeatureSpecification;
				delete label1;
				delete label2;
				delete txtOutput;
				delete btnBrowse;
				delete btnCancel;
				delete btnOK;
				delete components;
			}

		private:
			void InitializeComponent();

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of ExportFeature
			/// </summary>
		public:
			ExportFeature();

	//		#endregion

	//		#region Methods

	//		#endregion

	//		#region Properties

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

			void btnBrowse_Click(std::any sender, EventArgs *e);

			void btnOK_Click(std::any sender, EventArgs *e);

			void btnCancel_Click(std::any sender, EventArgs *e);

			/// <summary>
			/// Gets the zero based integer index
			/// </summary>
		public:
			int getFeaturesIndex() const;

			/// <summary>
			/// Gets or sets the string filename.  Setting this will not actually use this value,
			/// but will make up a new value based on the entered value.
			/// </summary>
			std::wstring getFilename() const;
			void setFilename(const std::wstring &value);

		};
	}
}
