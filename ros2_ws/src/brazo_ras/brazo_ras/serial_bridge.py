import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32MultiArray
from std_srvs.srv import Trigger
import serial
import time

class SerialBridgeNode(Node):
    def __init__(self):
        super().__init__('serial_bridge')
        
        # Configurar puerto serial (ajusta /dev/ttyUSB0 si tu ESP32 aparece en otro puerto)
        self.declare_parameter('port', '/dev/ttyUSB0')
        self.declare_parameter('baudrate', 115200)
        port = self.get_parameter('port').value
        baud = self.get_parameter('baudrate').value

        try:
            self.ser = serial.Serial(port, baud, timeout=1)
            time.sleep(2) # Esperar reinicio de la ESP32 al abrir el puerto
            self.get_logger().info(f'Conectado a la ESP32 en {port} a {baud} baudios.')
        except Exception as e:
            self.get_logger().error(f'No se pudo abrir el puerto {port}: {e}')
            self.ser = None

        # 1. Suscriptor para mover los 4 ángulos [Base, Hombro, Codo, Pinza]
        self.subscription = self.create_subscription(
            Int32MultiArray,
            '/brazo/angulos',
            self.angulos_callback,
            10
        )

        # 2. Servicios para rutinas (Pick & Place y Home)
        self.srv_pick = self.create_service(Trigger, '/brazo/pick_and_place', self.pick_callback)
        self.srv_home = self.create_service(Trigger, '/brazo/home', self.home_callback)

    def enviar_serial(self, comando: str):
        if self.ser and self.ser.is_open:
            trama = f"{comando}\n"
            self.ser.write(trama.encode('utf-8'))
            self.get_logger().info(f'Enviado a ESP32 -> {comando}')
            return True
        self.get_logger().error('Puerto serial no conectado.')
        return False

    def angulos_callback(self, msg):
        if len(msg.data) == 4:
            b, h, c, p = msg.data
            self.enviar_serial(f"M{b},{h},{c},{p}")
        else:
            self.get_logger().warn('Se esperaban exactamente 4 ángulos: [base, hombro, codo, pinza]')

    def pick_callback(self, request, response):
        exito = self.enviar_serial("R")
        response.success = exito
        response.message = "Rutina Pick & Place iniciada" if exito else "Error de conexión serial"
        return response

    def home_callback(self, request, response):
        exito = self.enviar_serial("O")
        response.success = exito
        response.message = "Brazo enviado a Home (90°)" if exito else "Error de conexión serial"
        return response

def main(args=None):
    rclpy.init(args=args)
    node = SerialBridgeNode()
    rclpy.spin(node)
    if node.ser:
        node.ser.close()
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()