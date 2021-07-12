#include "Changeable.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void Changeable::ForceChange()
		{
		}

		void Changeable::ResumeChanges()
		{
			_suspendLevel -= 1;
			if (ChangesSuspended == false)
			{
				if (_changed)
				{
					OnChanged();
				}
			}
			if (_suspendLevel < 0)
			{
				_suspendLevel = 0;
			}
		}

		void Changeable::SuspendChanges()
		{
			if (_suspendLevel == 0)
			{
				_changed = false;
			}
			_suspendLevel += 1;

			// using an integer allows many nested levels of suspension to exist, 
			// resuming events only once all the nested resumes are called.
		}

		bool Changeable::ChangesSuspended::get()
		{
			return (_suspendLevel > 0);
		}

		void Changeable::OnChanged()
		{

			if (_ignoreChanges)
			{
				return; // this prevents infinite loops by ignoring changes that were initiated by the OnChanged event
			}
			if (ChangesSuspended)
			{
				_changed = true;
				return;
			}
			_ignoreChanges = true;
			Changed(this, gcnew EventArgs());
			_ignoreChanges = false;
		}
	}
}
