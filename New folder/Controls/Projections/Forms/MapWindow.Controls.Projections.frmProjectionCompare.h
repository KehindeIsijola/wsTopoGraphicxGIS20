#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			class frmProjectionCompare : public Form
			{
				// project projection
			private:
				MapWinGIS::GeoProjection *m_projectProj = nullptr;

				// layer projection
				MapWinGIS::GeoProjection *m_layerProj = nullptr;

				ProjectionDatabase *m_database = nullptr;

				/// <summary>
				/// Creates a new instance of the frmProjectionCompare class
				/// </summary>
			public:
				virtual ~frmProjectionCompare()
				{
					this->Dispose(true);

					delete m_projectProj;
					delete m_layerProj;
					delete m_database;
					delete components;
					delete lblLayer;
					delete lblProject;
					delete txtProject;
					delete txtLayer;
					delete btnLayer;
					delete btnOk;
					delete btnProject;
					delete chkWkt;
				}

				frmProjectionCompare(MapWinGIS::GeoProjection *projectProj, MapWinGIS::GeoProjection *layerProj, ProjectionDatabase *database);

				/// <summary>
				/// Shows properties for the selected projection
				/// </summary>
			private:
				void ShowProjectionProperties(MapWinGIS::GeoProjection *proj);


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

				System::Windows::Forms::Label *lblLayer;
				System::Windows::Forms::Label *lblProject;
				System::Windows::Forms::TextBox *txtProject;
				System::Windows::Forms::TextBox *txtLayer;
				System::Windows::Forms::Button *btnLayer;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnProject;
				System::Windows::Forms::CheckBox *chkWkt;
			};
		}
	}
}
