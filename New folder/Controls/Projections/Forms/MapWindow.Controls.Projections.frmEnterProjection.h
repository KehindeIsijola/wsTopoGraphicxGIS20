#pragma once

#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class CoordinateSystem; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectionDatabase; } } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			class frmEnterProjection : public Form
			{
				// Projections already present in the list
			private:
				IEnumerable<std::wstring> *m_existingList = nullptr;

				// the base coordinate system
				CoordinateSystem *m_coordinateSystem = nullptr;

				// reference to projection database
				ProjectionDatabase *m_database = nullptr;

				/// <summary>
				/// Creates a new instance of the frmEnterProjection class
				/// </summary>
			public:
				virtual ~frmEnterProjection()
				{
					this->Dispose(true);

					delete m_existingList;
					delete m_coordinateSystem;
					delete m_database;
					delete components;
					delete label1;
					delete btnOk;
					delete button1;
					delete textBox1;
				}

				frmEnterProjection(CoordinateSystem *coordSystem, IEnumerable<std::wstring> *list, ProjectionDatabase *database);

				/// <summary>
				/// Analyzes user input. Closes the dialog if needed.
				/// </summary>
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

				System::Windows::Forms::Label *label1;
				System::Windows::Forms::Button *btnOk;
				System::Windows::Forms::Button *button1;
			public:
				System::Windows::Forms::TextBox *textBox1;
			};
		}
	}
}
