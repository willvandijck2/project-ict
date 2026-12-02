using System;
using System.IO.Ports;
using System.Windows;
using System.Windows.Controls;


namespace Demo_COM_port_5
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        SerialPort _serialPort;
        int previousData = 0;
        int lives = 3;
        int highscore = 0;
        int level = 1;
        public MainWindow()
        {
            InitializeComponent();

            // Een seriële poort aanmaken.
            _serialPort = new SerialPort();
            // Bij ontvangen van data, een event handler oproepen.
            _serialPort.DataReceived += _serialPort_DataReceived;

            cbxComPorts.Items.Add("None");
            foreach (string s in SerialPort.GetPortNames())
                cbxComPorts.Items.Add(s);
        }

        private void _serialPort_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            // Lees alle tekst binnen tot er een new line passeert (\n).
            string receivedText = _serialPort.ReadLine().Trim();

            // Geef de ontvangen data via de Dispatcher door naar de UI-thread.
            // Gebruik daarvoor een Action. Action wordt later in het vak OOP nog behandeld.
            Dispatcher.Invoke(new Action<string>(UpdateLabel), receivedText);
        }

        private void UpdateLabel(string receivedText)
        {
            if (receivedText != "Reboot")
            {
                if (previousData > Convert.ToInt16(receivedText))
                {
                    level = 2;
                    lives = 3;
                }
                if (previousData == Convert.ToInt16(receivedText))
                {
                    lives -= 1;
                }
                if (previousData < Convert.ToInt16(receivedText))
                {
                    level += 1;
                }

                if (Convert.ToInt16(receivedText) > highscore)
                {
                    highscore = Convert.ToInt16(receivedText);
                }
                if (Convert.ToInt16(receivedText) == previousData + 5)
                {
                    if (lives < 3)
                    {
                        lives += 1;
                    }
                }
                lbllevel.Content = level;
                lblReceivedData.Content = receivedText;
                lbllives.Content = lives;
                lblHighscore.Content = highscore;

                previousData = Convert.ToInt16(receivedText);
            }
        }

        private void cbxComPorts_SelectionChanged(object sender, SelectionChangedEventArgs e)
        {
            if (_serialPort != null)
            {
                if (_serialPort.IsOpen)
                    _serialPort.Close();

                if (cbxComPorts.SelectedItem.ToString() != "None")
                {
                    _serialPort.PortName = cbxComPorts.SelectedItem.ToString();
                    _serialPort.Open();
                }
            }
        }

        private void Window_Closing(object sender, System.ComponentModel.CancelEventArgs e)
        {
            if (_serialPort != null)
                _serialPort.Dispose();
        }
    }
}
