#pragma once

#include <vector>
#include "exceptionhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// Shows list of options to choose from
			/// </summary>
			class frmProjectionMismatch : public Form
			{
				// project projection
			private:
				MapWinGIS::GeoProjection *m_projectProj = nullptr;

				// layer projection
				MapWinGIS::GeoProjection *m_layerProj = nullptr;

				// db to show projection infor
				ProjectionDatabase *m_database = nullptr;

				/// <summary>
				/// Creates a new instance of frmProjectionMismatch class. ShowProjectionMismatch and ShowProjectionAbsence
				/// calls are needed to to the job.
				/// </summary>
			public:
				virtual ~frmProjectionMismatch()
				{
					this->Dispose(true);

					delete m_projectProj;
					delete m_layerProj;
					delete m_database;
					delete components;
					delete lblMessage;
					delete listBox1;
					delete chkUseAnswerLater;
					delete btnOk;
					delete btnCancel;
					delete pictureBox1;
					delete chkShowMismatchWarning;
					delete btnLayer;
					delete toolTip1;
				}

				frmProjectionMismatch(ProjectionDatabase *database);

				/// <summary>
				/// Closes the form
				/// </summary>
			private:
				void listBox1_DoubleClick(std::any sender, EventArgs *e);

				/// <summary>
				/// Shows list of options for projection mismatch situations
				/// </summary>
				/// <param name="dontShow">User has marked 'never show the dialog' checkbox</param>
			public:
				int ShowProjectionMismatch(ArrayList *list, int selectedIndex, MapWinGIS::GeoProjection *projectProj, MapWinGIS::GeoProjection *layerProj, bool &useForOthers, bool &dontShow);

				/// <summary>
				/// Shows projection absence dialog
				/// </summary>
				int ShowProjectionAbsence(ArrayList *list, int selectedIndex, MapWinGIS::GeoProjection *projectProj, bool &useForOthers, bool &dontShow);

				/// <summary>
				/// Shows the dialog
				/// </summary>
			private:
				int ShowProjectionDialog(ArrayList *list, int selectedIndex, bool &useForOthers, bool &neverShowDialog);




				/// <summary>
				/// Required designer variable.
				/// </summary>
				System::ComponentModel::IContainer *components = nullptr;

				/// <summary>
				/// Clean up any resources being used.
				/// </summary>
				/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
				void Dispose(bool disposing);

		//		#region Windows Form Designer generated code

				/// <summary>
				/// Required method for Designer support - do not modify
				/// the contents of this method with the code editor.
				/// </summary>
				void InitializeComponent();

		//		#endregion

				System::Windows::Forms::Label *lblMessage;
				System::Windows::Forms::ListBox *listBox1;
			public:
				System::Windows::Forms::CheckBox *chkUseAnswerLater;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnCancel;
			private:
				System::Windows::Forms::PictureBox *pictureBox1;
			public:
				System::Windows::Forms::CheckBox *chkShowMismatchWarning;
			private:
				System::Windows::Forms::Button *btnLayer;
				System::Windows::Forms::ToolTip *toolTip1;
			};
		}
	}
}
