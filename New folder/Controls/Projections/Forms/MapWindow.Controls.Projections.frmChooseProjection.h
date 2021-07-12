#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class IMapWin; } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionTreeView; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			/// <summary>
			/// Simple GUI fro choosing projection
			/// </summary>
			class frmChooseProjection : public Form
			{
				/// <summary>
				/// Creates a new instance of frmProjectionChooser class
				/// It's assumed that database isn't read yet
				/// </summary>
			public:
				virtual ~frmChooseProjection()
				{
					this->Dispose(true);

					delete components;
					delete btnOk;
					delete btnCancel;
					delete projectionTreeView1;
					delete label1;
				}

				frmChooseProjection(MapWindow::Interfaces::IMapWin *mapWin);

				/// <summary>
				/// Creates a new instance of frmProjectionChooser class. 
				/// It's assumed that database is read already.
				/// </summary>
				frmChooseProjection(ProjectionDatabase *database, MapWindow::Interfaces::IMapWin *mapWin);

			private:
				void btnOk_Click(std::any sender, EventArgs *e);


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

				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *btnCancel;
			public:
				ProjectionTreeView *projectionTreeView1;
			private:
				System::Windows::Forms::Label *label1;
			};
		}
	}
}
