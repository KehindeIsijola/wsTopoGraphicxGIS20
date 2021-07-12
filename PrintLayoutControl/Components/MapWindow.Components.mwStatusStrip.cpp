using namespace System;

#include "TopoGraphicxGIS.Components.mwStatusStrip.h"

using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		mwStatusStrip::mwStatusStrip()
		{
			InitializeComponent();
		}

		void mwStatusStrip::Progress(String ^key, int percent, String ^message)
		{
			if (InvokeRequired)
			{
				UpdateProg ^prg = gcnew TopoGraphicxGIS::Components::mwStatusStrip::UpdateProg(this, &mwStatusStrip::UpdateProgress);
				BeginInvoke(prg, gcnew array<Object^> {key, percent, message});
			}
			else
			{
				UpdateProgress(key, percent, message);
			}

		}

		void mwStatusStrip::UpdateProgress(String ^key, int percent, String ^message)
		{
			bool valueUpdated = false;
			bool messageUpdated = false;
			for each (ToolStripItem ^itm in Items)
			{
				ToolStripProgressBar ^pb = dynamic_cast<ToolStripProgressBar^>(itm);
				if (pb != nullptr)
				{
					if (valueUpdated)
					{
						continue;
					}
					// We found a progress bar, so update the progress
					pb->Value = percent;
					valueUpdated = true;
				}
				ToolStripStatusLabel ^sl = dynamic_cast<ToolStripStatusLabel^>(itm);
				if (sl != nullptr)
				{
					if (messageUpdated)
					{
						continue;
					}
					sl->Text = message;
					messageUpdated = true;
				}
			}

		}

		void mwStatusStrip::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void mwStatusStrip::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
