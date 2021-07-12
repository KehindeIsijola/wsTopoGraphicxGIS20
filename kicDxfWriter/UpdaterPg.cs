using System;
using System.Collections.Generic;
using System.Data;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Windows.Threading;

namespace UpdaterPg
{
    public delegate void PipeMessageDelegate(string message);

    public partial class MainWindow : Window
    {
        private static MainWindow instanceMain = null;
        public static void ShowMsg(String strMsg, bool isClear = false)
        {
            if (instanceMain != null && instanceMain._contentLoaded)
            {
                Action action = delegate()
                {
                    if (isClear)
                        instanceMain.txtMsg.Text = "";

                    instanceMain.txtMsg.Text += 
                        String.Format("{0}\t{1}\r\n", DateTime.Now.ToString(), strMsg);
                };
                instanceMain.Dispatcher.Invoke(DispatcherPriority.Normal, action);
            }
        }
        
        private PipeServer mPipeServer;
        public MainWindow()
        {
            InitializeComponent();
            instanceMain = this;
            
            // creation pipe server
            mPipeServer = new PipeServer();
            mPipeServer.PipeMessage += new DelegateMessage(PipesMessageHandler);
        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            // start pipe server
            mPipeServer.Listen("Updater");
        }

        private void Window_Closing(object sender, System.ComponentModel.CancelEventArgs e)
        {
            mPipeServer.PipeMessage -= new DelegateMessage(PipesMessageHandler);
        }

        private void PipesMessageHandler(string message)
        {
            try
            {
                Debug.WriteLine(String.Format("'{0}' receive", message));

                String strMessege = message.Replace("\0", "");
                String[] strProcessInfo = strMessege.Split(new String[] { "||" }, 
                                          StringSplitOptions.RemoveEmptyEntries);
                if (strProcessInfo != null &&
                    strProcessInfo.Length >= 4)
                {
                    if (strProcessInfo[0].Equals
                            ("UPDATE", StringComparison.OrdinalIgnoreCase))
                        StartUpdateProcess(strProcessInfo);
                }
            }
            catch (Exception ex)
            {
                Debug.WriteLine(ex.ToString());
            }
        }

        private void StartUpdateProcess(String[] strProcessInfo)
        {
            String strRoot = 
                System.IO.Path.GetDirectoryName
                       (Process.GetCurrentProcess().MainModule.FileName);

            String strProcName = strProcessInfo[1];
            String strProcId = strProcessInfo[2];

            String strExtractTime = strProcessInfo[3];
            String strExtractDir = String.Format
                       ("{0}\\SWUpdate\\{1}", strRoot, strExtractTime);

            int nProcId;
            if (Int32.TryParse(strProcId, out nProcId))
            {
                try
                {
                    this.Dispatcher.BeginInvoke
                          (new Action(() => { this.WindowState = WindowState.Normal; }));

                    ShowMsg(
                        String.Format("start('{0}') update", strProcName), true);

                    #region kill caller program
                    Process findProc = Process.GetProcessById(nProcId);
                    if (findProc != null)
                    {
                        findProc.Kill();
                        Thread.Sleep(1000);
                    }
                    #endregion

                    String strNewPatchDir = String.Format("{0}\\NEW", strExtractDir);
                    String strCopyToDir = String.Format("{0}\\", strRoot);
                    Copy(strNewPatchDir, strCopyToDir);

                    Debug.WriteLine(String.Format("copy from '{0}' to '{1}'", 
                                    strNewPatchDir, strCopyToDir));
                    Thread.Sleep(1000);

                    #region restart caller program
                    String strFilePath = String.Format("{0}\\{1}.exe", strRoot, strProcName);
                    
                    Debug.WriteLine(String.Format("restart '{0}'", strFilePath));

                    ProcessStartInfo startInfo = new ProcessStartInfo(strFilePath);
                    startInfo.Arguments = String.Format(
                        "MSG||{0}||Program restart due to be updated",
                        strExtractTime);
                    Process.Start(startInfo);

                    ShowMsg(
                        String.Format("Complete ('{0}') update! 
                                       Restart program.", strProcName));

                    Thread.Sleep(500);
                    this.Dispatcher.BeginInvoke(new Action(() => 
                           { this.WindowState = WindowState.Minimized; }));

                    #endregion
                }
                catch (Exception e)
                {
                    ShowMsg(e.ToString());
                }
            }
            else
            {
                Debug.WriteLine(String.Format("Fail process Id : {0}", nProcId));
            }
        }

        private void Copy(string sourceDir, string targetDir)
        {
            if (!Directory.Exists(targetDir))
            {
                Directory.CreateDirectory(targetDir);
                Debug.WriteLine(String.Format("'{0}' folder created", targetDir));
            }

            foreach (var file in Directory.GetFiles(sourceDir))
            {
                File.Copy(file, System.IO.Path.Combine
                     (targetDir, System.IO.Path.GetFileName(file)), true);

                Debug.WriteLine(String.Format("copy from '{0}' to '{1}'", file, targetDir));
            }

            // recursive copy
            foreach (var directory in Directory.GetDirectories(sourceDir))
                Copy(directory, System.IO.Path.Combine(targetDir, 
                                 System.IO.Path.GetFileName(directory)));
        }
    }
}

