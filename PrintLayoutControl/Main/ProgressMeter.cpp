#include "ProgressMeter.h"
#include "IProgHandler.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		ProgressMeter::ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage, TimeSpan EstimatedTime)
		{
			_progressHandler = progressHandler;
			_baseMessage = baseMessage;
			_timeSpan = EstimatedTime;
			_endValue = EstimatedTime.TotalSeconds * 1000;

			_timer = gcnew System::Windows::Forms::Timer();
			_timer->Interval = Convert::ToInt32(_timeSpan.TotalSeconds * 10); // Attempt to have a tick once during each estimated percentile
			//_timer.Interval = 100;
			_timer->Tick += gcnew EventHandler(this, &ProgressMeter::_timer_tick);
			_timer->Start(); // Timers should be on another thread...
		}

		void ProgressMeter::_timer_tick(Object ^sender, EventArgs ^e)
		{
			CurrentPercent++;
		}

		ProgressMeter::ProgressMeter() : ProgressMeter(nullptr, "Calculating values.", 100)
		{

		}

		ProgressMeter::ProgressMeter(IProgressHandler ^progressHandler) : ProgressMeter(progressHandler, "Calculating values.", 100)
		{

		}

		ProgressMeter::ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage) : ProgressMeter(progressHandler, baseMessage, 100)
		{

		}

		ProgressMeter::ProgressMeter(IProgressHandler ^progressHandler, String ^baseMessage, Object ^endValue)
		{
			_endValue = Convert::ToDouble(endValue);
			_progressHandler = progressHandler;
			Reset();
			_baseMessage = baseMessage;

		}

		void ProgressMeter::Reset()
		{
			_prog = 0;
			_oldProg = 0;
			_baseMessage = "Ready.";
			if (_timer != nullptr)
			{
				_timer->Stop();
			}
			if (_silent == true)
			{
				return;
			}
			if (_progressHandler == nullptr)
			{
				return;
			}
			_progressHandler->Progress(_baseMessage, _prog, _baseMessage);
			System::Windows::Forms::Application::DoEvents(); // Allow the form to update a status bar if necessary.
		}

		String ^ProgressMeter::Key::get()
		{
			return _baseMessage;
		}

		void ProgressMeter::Key::set(String ^value)
		{
			_baseMessage = value;
		}

		int ProgressMeter::CurrentPercent::get()
		{
			return _prog;
		}

		void ProgressMeter::CurrentPercent::set(int value)
		{
			int val = value;
			if (val < 0)
			{
				val = 0;
			}
			if (val > 100)
			{
				if (_timer != nullptr)
				{
					_timer->Stop();
				}
				val = 100;
			}
			_prog = val;
			if (_prog >= _oldProg + _stepPercent)
			{
				SendProgress();
				_oldProg = _prog;
			}
		}

		Object ^ProgressMeter::CurrentValue::get()
		{
			return safe_cast<Object^>(_value);
		}

		void ProgressMeter::CurrentValue::set(Object ^value)
		{
			_value = Convert::ToDouble(value);
			if (_startValue < _endValue)
			{
				CurrentPercent = Convert::ToInt32(Math::Round(100 * (_value - _startValue) / (_endValue - _startValue)));
			}
			else
			{
				CurrentPercent = Convert::ToInt32(Math::Round(100 * (_startValue - _value) / (_startValue - _endValue)));
			}

		}

		Object ^ProgressMeter::EndValue::get()
		{
			return safe_cast<Object^>(_endValue);
		}

		void ProgressMeter::EndValue::set(Object ^value)
		{
			_endValue = Convert::ToDouble(value);
		}

		bool ProgressMeter::Silent::get()
		{
			return _silent;
		}

		void ProgressMeter::Silent::set(bool value)
		{
			_silent = value;
		}

		Object ^ProgressMeter::StartValue::get()
		{
			return safe_cast<Object^>(_startValue);
		}

		void ProgressMeter::StartValue::set(Object ^value)
		{
			_startValue = Convert::ToDouble(value);
		}

		int ProgressMeter::StepPercent::get()
		{
			return _stepPercent;
		}

		void ProgressMeter::StepPercent::set(int value)
		{
			_stepPercent = value;
			if (_stepPercent < 1)
			{
				_stepPercent = 1;
			}
			if (_stepPercent > 100)
			{
				_stepPercent = 100;
			}
		}

		int ProgressMeter::PreviousPercent::get()
		{
			return _oldProg;
		}

		void ProgressMeter::PreviousPercent::set(int value)
		{
			int val = value;

			if (val < 0)
			{
				val = 0;
			}
			if (val > 100)
			{
				val = 100;
			}
			_oldProg = value;
		}

		IProgressHandler ^ProgressMeter::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void ProgressMeter::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		void ProgressMeter::SendProgress()
		{
			if (_silent == true)
			{
				return;
			}
			if (_progressHandler == nullptr)
			{
				return;
			}
			_progressHandler->Progress(_baseMessage, _prog, _baseMessage + ", " + _prog.ToString() + "% Complete.");
			System::Windows::Forms::Application::DoEvents(); // Allow the form to update a status bar if necessary.

		}
	}
}
