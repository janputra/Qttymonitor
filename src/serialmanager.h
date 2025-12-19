#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QList>
#include <QVariant>


class SerialManager : public QObject {
  Q_OBJECT

 public:
  explicit SerialManager(QObject *parent = nullptr);
  ~SerialManager();

  Q_INVOKABLE bool openPort(const QString &portName);
  Q_INVOKABLE void setBaudRate(const QString &baudrate);
  Q_INVOKABLE void setDataBits(const QString &dataBits);
  Q_INVOKABLE void setParity(const QString &parity);
  Q_INVOKABLE void setStopBits(const QString &stopBits);
  Q_INVOKABLE void closePort();
  [[nodiscard]] bool isPortOpen() const;
  [[nodiscard]] QVariantList getPortNameList() const;

 public slots:
  void writeData(const QByteArray &data);

 signals:
  void errorOccurred(const QString &errorString);
  void dataReceived(const QByteArray &data);
  void portChanged();

 private slots:
  void onReadyRead();
  void onErrorOccurred(QSerialPort::SerialPortError error);

 private:
  QSerialPort *m_serialPort;
  QVariantList portnamelist;

  Q_PROPERTY(QVariantList portnamelist READ getPortNameList)
  Q_PROPERTY(bool portopened READ isPortOpen NOTIFY portChanged)
};

#endif  // SERIALMANAGER_H