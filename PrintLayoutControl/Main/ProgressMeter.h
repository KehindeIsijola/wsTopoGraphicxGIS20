#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Main { ref class IProgressHandler; } }

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Main
	{
		/// <summary>
		/// This handles the methodology of progress messaging in one place to make it easier to update.
		/// </summary>
		public ref class ProgressMeter
		{
		private:
			int _oldProg = 0; // the previous progress level
			int _prog = 0; // the current progress level
			IProgressHandler ^_progressHandler;
			String ^_baseMessage;
			double _startValue = 0;
			double _endValue = 100;
			TimeSpan _timeSpan;
			double _value = 0;
			bool _silent = false;
			int _stepPercent = 1;
			System::Windows::Forms::Timer ^_timer;



			#pragma region Constructors

			/// <summary>
			/// Constructs a Time-Based progress meter that shows progress against an expected time.
			/// </summary>
			/// <param name="progressHandler"></param>
			/// <param name="baseMessage"></param>
			/// <param name="EstimatedTime"></param>
		public:
			ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage, TimeSpan EstimatedTime);




		private:
			void _timer_tick(Object ^sender, EventArgs ^e);



			/// <summary>
			/// Intializes a new progress meter, but doesn't support the IProgressHandler unless one is specified.
			/// </summary>
		public:
			ProgressMeter();

			/// <summary>
			/// A progress meter can't actually do anything without a progressHandler, which actually displays the status.
			/// </summary>
			/// <param name="progressHandler">An IProgressHandler that will actually handle the status messages sent by this meter.</param>
			ProgressMeter(IProgressHandler ^progressHandler);

			/// <summary>
			/// A progress meter that simply keeps track of progress and is capable of sending progress messages.
			/// This assumes a MaxValue of 100 unless it is changed later.
			/// </summary>
			/// <param name="progressHandler">Any valid IProgressHandler that will display progress messages</param>
			/// <param name="baseMessage">A base message to use as the basic status for this progress handler.</param>
			ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage);

			/// <summary>
			/// A progress meter that simply keeps track of progress and is capable of sending progress messages.
			/// </summary>
			/// <param name="progressHandler">Any valid implementation if IProgressHandler that will handle the progress function</param>
			/// <param name="baseMessage">The message without any progress information.</param>
			/// <param name="endValue">Percent shoudl show a range between the MinValue and MaxValue.  MinValue is assumed to be 0.</param>
			ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage, Object ^endValue);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Resets the progress meter to the 0 value.  This sets the status message to "Ready.".
			/// </summary>
			void Reset();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string that does not include any mention of progress percentage, but specifies what is occuring.
			/// </summary>
			property String ^Key
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the current integer progress level from 0 to 100.  If a new update is less than or equal to the previous
			/// value, then no progress will be displayed by the ProgressMeter.  Values less than 0 are set to 0.  Values greater than
			/// 100 are set to 100.
			/// </summary>
			property int CurrentPercent
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the current value relative to the specified MaxValue in order to update the progress.
			/// Setting this will also update OldProgress if there is an integer change in the percentage, and send
			/// a progress message to the IProgressHandler interface.
			/// </summary>
			property Object ^CurrentValue
			{
				Object ^get();
				void set(Object ^value);
			}

			/// <summary>
			/// The value that defines when the meter should show as 100% complete.
			/// EndValue can be less than StartValue, but values closer to EndValue
			/// will show as being closer to 100%.
			/// </summary>
			property Object ^EndValue
			{
				Object ^get();
				void set(Object ^value);
			}

			/// <summary>
			/// Gets or sets whether the progress meter should send messages to the IProgressHandler.
			/// By default Silent is false, but setting this to true will disable the messaging portion.
			/// </summary>
			property bool Silent
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// The minimum value defines when the meter should show as 0% complete.
			/// </summary>
			property Object ^StartValue
			{
				Object ^get();
				void set(Object ^value);

			}

			/// <summary>
			/// An integer value that is 1 by default.  Ordinarilly this will send a progress message only when the integer progress
			/// has changed by 1 percentage point.  For example, if StepPercent were set to 5, then a progress update would only
			/// be sent out at 5%, 10% and so on.  This helps reduce overhead in cases where showing status messages is actually
			/// the majority of the processing time for the function.
			/// </summary>
			property int StepPercent
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the previous integer progress level from 0 to 100.  If a new update is less than or equal to the previous
			/// value, then no progress will be displayed by the ProgressMeter.  Values less than 0 are set to 0.  Values greater than
			/// 100 are set to 100.
			/// </summary>
			property int PreviousPercent
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the progress handler for this meter
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();
				void set(IProgressHandler ^value);
			}


			/// <summary>
			/// Sends a progress message to the IProgressHandler interface with the current message and progres
			/// </summary>
			void SendProgress();

			#pragma endregion

		};
	}
}
