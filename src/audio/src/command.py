#!/usr/bin/env python3

from pydub import AudioSegment
from pydub.playback import play
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
from pathlib import Path

class AudioCommandNode(Node):
    def __init__(self):
        super().__init__('audio_command_node')
        self.subscription = self.create_subscription(
            String,
            'audio_command',
            self.listener_callback,
            10)
        self.subscription  # prevent unused variable warning

    def listener_callback(self, msg):
        self.get_logger().info(f'Received audio command: {msg.data}')
        if msg.data == 'greet':
            self.play_sound('greet.wav')
        elif msg.data == 'charging':
            self.play_sound('charging.wav')
        elif msg.data == 'not_charging':
            self.play_sound('discharging.mp3', format="mp3")

    def play_sound(self, file_name="greet.wav", format="wav"):
        sound_path = Path(__file__).resolve().parents[3] / "sounds" / file_name
        sound = AudioSegment.from_file(sound_path, format=format)
        play(sound)

def main(args=None):
    rclpy.init(args=args)
    audio_command_node = AudioCommandNode()
    rclpy.spin(audio_command_node)
    audio_command_node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
