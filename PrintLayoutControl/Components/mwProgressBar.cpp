#include "mwProgressBar.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		mwProgressBar::mwProgressBar()
		{

		}

		void mwProgressBar::Progress(String ^key, int percent, String ^message)
		{
			if (InvokeRequired)
			{
				UpdateProg ^prg = gcnew TopoGraphicxGIS::Components::mwProgressBar::UpdateProg(this, &mwProgressBar::UpdateProgress);
				BeginInvoke(prg, gcnew array<Object^> {key, percent, message});
			}
			else
			{
				UpdateProgress(key, percent, message);
			}

		}

		void mwProgressBar::UpdateProgress(String ^key, int percent, String ^message)
		{
			Value = percent;
		}
	}
}
