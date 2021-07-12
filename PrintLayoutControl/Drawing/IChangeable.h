#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/24/2009 9:12:08 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IChangeable
		/// </summary>
		public interface class IChangeable
		{
			#pragma region Events

			/// <summary>
			/// Occurs when members are added to or removed from this collection.  If SuspendChanges
			/// is called, this will temporarilly prevent this event from firing, until ResumeEvents
			/// has been called.
			/// </summary>
			event EventHandler ^Changed;


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Resumes the events.  If any changes occured during the period of time when
			/// the events were suspended, this will automatically fire the chnaged event.
			/// </summary>
			void ResumeChanges();


			/// <summary>
			/// Causes this filter collection to suspend the Changed event, so that
			/// it will only be fired once after a series of updates.
			/// </summary>
			void SuspendChanges();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// To suspend events, call SuspendChanges.  Then to resume events, call ResumeEvents.  If the
			/// suspension is greater than 0, then events are suspended.
			/// </summary>
			property bool ChangesSuspended{bool get();}


			#pragma endregion



		};
	}
}
