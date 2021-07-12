using UpdateLib;

private void FormMain_Load(object sender, EventArgs e)
{
    SWUpdateManager swManager = SWUpdateManager.GetInstance;
    swManager.StartCheckNewVersion();
}

private void FormMain_FormClosing(object sender, FormClosingEventArgs e)
{
    SWUpdateManager swManager = SWUpdateManager.GetInstance;
    swManager.StopCheckNewVersion();
}
