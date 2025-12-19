#include "serialmanager.h"

#include <QDebug>
#include <QThread>

SerialManager::SerialManager(QObject *parent)
    : QObject(parent), m_serialPort(new QSerialPort(this)) {

  for(auto portinfo: QSerialPortInfo::availablePorts()){
#ifdef Q_OS_WIN
    portnamelist.append(portinfo.portName());
#else
    portnamelist.append("/dev/"+ portinfo.portName());
#endif
  }

  connect(m_serialPort, &QSerialPort::readyRead, this,
          &SerialManager::onReadyRead);
  connect(m_serialPort, &QSerialPort::errorOccurred, this,
          &SerialManager::onErrorOccurred);
  connect(this, &QObject::destroyed, m_serialPort, &QSerialPort::deleteLater);
}

SerialManager::~SerialManager() { closePort(); }

bool SerialManager::openPort(const QString &portName) {
  if (m_serialPort->isOpen()) {
    qDebug() << "Port is already open";
    return false;
  }

  m_serialPort->setPortName(portName);
  if (!m_serialPort->open(QIODevice::ReadWrite)) {
    qDebug() << "Failed to open port" << portName << ": "
             << m_serialPort->errorString();
    emit errorOccurred(m_serialPort->errorString());
    return false;
  }
  qInfo()<< "Opening port:" << portName;
  emit portChanged();
  return true;
}

void SerialManager::setBaudRate(const QString &baudRate) {
  bool ok;
  int baud = baudRate.toInt(&ok);
  if(!ok){
    qDebug() << "Invalid baudrate format:" << baudRate;
  }
  m_serialPort->setBaudRate(baud);

}

void SerialManager::setDataBits(const QString &dataBits) {
  bool ok;
  int bits = dataBits.toInt(&ok);

  if (!ok) {
    qDebug() << "Invalid data bits format:" << dataBits;
    return;
  }

  switch (bits) {
    case 5:
      m_serialPort->setDataBits(QSerialPort::Data5);
      break;
    case 6:
      m_serialPort->setDataBits(QSerialPort::Data6);
      break;
    case 7:
      m_serialPort->setDataBits(QSerialPort::Data7);
      break;
    case 8:
      m_serialPort->setDataBits(QSerialPort::Data8);
      break;
    default:
      qDebug() << "Unsupported data bits:" << bits;
      break;
  }
}

void SerialManager::setParity(const QString &parity) {
  if (parity == "None") {
    m_serialPort->setParity(QSerialPort::NoParity);
  } else if (parity == "Even") {
    m_serialPort->setParity(QSerialPort::EvenParity);
  } else if (parity == "Odd") {
    m_serialPort->setParity(QSerialPort::OddParity);
  } else if (parity == "Space") {
    m_serialPort->setParity(QSerialPort::SpaceParity);
  } else if (parity == "Mark") {
    m_serialPort->setParity(QSerialPort::MarkParity);
  } else {
    qDebug() << "Invalid parity:" << parity;
  }
}

void SerialManager::setStopBits(const QString &stopBits) {
  if (stopBits == "1") {
    m_serialPort->setStopBits(QSerialPort::OneStop);
  } else if (stopBits == "1.5") {
    m_serialPort->setStopBits(QSerialPort::OneAndHalfStop);
  } else if (stopBits == "2") {
    m_serialPort->setStopBits(QSerialPort::TwoStop);
  } else {
    qDebug() << "Invalid stop bits:" << stopBits;
  }
}

void SerialManager::closePort() {
  if (!m_serialPort->isOpen()) return;

  m_serialPort->clear();
  m_serialPort->close();
  QThread::msleep(100); // Ensure port is closed before next action
  emit portChanged();
  qInfo()<<"Closing Serial Port";
}


bool SerialManager::isPortOpen() const { return m_serialPort->isOpen(); }

QVariantList SerialManager::getPortNameList() const{
  return portnamelist;
}

void SerialManager::writeData(const QByteArray &data) {
  if (!m_serialPort->isOpen()) {
    qDebug() << "Cannot write data - port is not open";
    emit errorOccurred("Port is not open");
    return;
  }

  qint64 bytesWritten = m_serialPort->write(data);
  if (bytesWritten == -1) {
    qDebug() << "Failed to write data:" << m_serialPort->errorString();
    emit errorOccurred("Failed to write data");
  } else if (bytesWritten != data.size()) {
    qDebug() << "Warning: Only" << bytesWritten << "of" << data.size()
             << "bytes written";
  }
}

void SerialManager::onReadyRead() {
  QByteArray data = m_serialPort->readAll();
  qDebug() << "Data received:" << data.toHex(':');
  if (!data.isEmpty()) {
    emit dataReceived(data);
  }
}

void SerialManager::onErrorOccurred(QSerialPort::SerialPortError error) {
  switch (error) {
    case QSerialPort::NoError:
      // No error occurred
      break;
    case QSerialPort::DeviceNotFoundError:
      qDebug() << "Device not found error";
      emit errorOccurred("Device not found");
      break;
    case QSerialPort::PermissionError:
      qDebug() << "Permission error - check if port is already in use";
      emit errorOccurred("Permission denied - port may be in use");
      break;
    case QSerialPort::OpenError:
      qDebug() << "Failed to open port";
      emit errorOccurred("Failed to open serial port");
      break;
    case QSerialPort::WriteError:
      qDebug() << "Write error occurred";
      emit errorOccurred("Failed to write data");
      break;
    case QSerialPort::ReadError:
      qDebug() << "Read error occurred";
      emit errorOccurred("Failed to read data");
      break;
    case QSerialPort::ResourceError:
      qDebug() << "Resource error - device may have been disconnected";
      emit errorOccurred("Device disconnected unexpectedly");
      closePort();  // Auto-close on resource error
      break;
    case QSerialPort::UnsupportedOperationError:
      qDebug() << "Unsupported operation error";
      emit errorOccurred("Unsupported operation");
      break;
    case QSerialPort::TimeoutError:
      qDebug() << "Timeout error";
      emit errorOccurred("Operation timed out");
      break;
    case QSerialPort::NotOpenError:
      qDebug() << "Port not open error";
      emit errorOccurred("Port is not open");
      break;
    default:
      qDebug() << "Unknown serial port error:" << error;
      emit errorOccurred("Unknown serial port error");
      break;
  }
}
