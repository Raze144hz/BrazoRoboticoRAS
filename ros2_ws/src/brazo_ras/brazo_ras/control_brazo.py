import rclpy
from rclpy.node import Node
from std_msgs.msg import Int32MultiArray
from std_srvs.srv import Trigger

class ControlBrazoNode(Node):
    def __init__(self):
        super().__init__('control_brazo')
        self.pub_angulos = self.create_publisher(Int32MultiArray, '/brazo/angulos', 10)
        self.cli_pick = self.create_client(Trigger, '/brazo/pick_and_place')
        self.cli_home = self.create_client(Trigger, '/brazo/home')

    def enviar_angulos(self, b, h, c, p):
        msg = Int32MultiArray()
        msg.data = [int(b), int(h), int(c), int(p)]
        self.pub_angulos.publish(msg)
        self.get_logger().info(f'Publicado en /brazo/angulos: {msg.data}')

    def llamar_servicio(self, cliente, nombre):
        if not cliente.wait_for_service(timeout_sec=2.0):
            self.get_logger().warn(f'Servicio {nombre} no disponible.')
            return
        req = Trigger.Request()
        future = cliente.call_async(req)
        rclpy.spin_until_future_complete(self, future)
        res = future.result()
        self.get_logger().info(f'Respuesta de {nombre}: {res.message}')

def main(args=None):
    rclpy.init(args=args)
    node = ControlBrazoNode()

    print("\n--- CONTROL ROS 2 BRAZO 4-DOF ---")
    print("Escribe 4 ángulos separados por espacio (ej: 90 120 60 35)")
    print("O escribe 'r' para Pick & Place, 'h' para Home, 'q' para salir.\n")

    try:
        while rclpy.ok():
            entrada = input("Comando > ").strip().lower()
            if entrada == 'q':
                break
            elif entrada == 'r':
                node.llamar_servicio(node.cli_pick, '/brazo/pick_and_place')
            elif entrada == 'h':
                node.llamar_servicio(node.cli_home, '/brazo/home')
            else:
                partes = entrada.split()
                if len(partes) == 4:
                    node.enviar_angulos(*partes)
                else:
                    print("Formato inválido. Usa: <base> <hombro> <codo> <pinza> (ej: 90 120 60 35)")
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()