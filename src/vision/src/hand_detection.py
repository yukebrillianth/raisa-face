#!/usr/bin/env python3
import cv2
import mediapipe as mp
import rclpy
from rclpy.duration import Duration
from rclpy.node import Node
from std_msgs.msg import Int8
from std_msgs.msg import String
from scalarpunk_interfaces.srv import EmotionCommand

mp_hands = mp.solutions.hands
mp_drawing = mp.solutions.drawing_utils

class HandDetection(Node):
    def __init__(self):
        super().__init__('hand_track_node')
        self.publisher = self.create_publisher(Int8, 'hand_gesture', 10)
        self.audio_publisher = self.create_publisher(String, 'audio_command', 10)
        self.declare_parameter('camera_device', '/dev/v4l/by-id/usb-Generic_Integrated_Camera_200901010001-video-index0')
        self.declare_parameter('smile_hold_seconds', 8.0)
        camera_path = self.get_parameter('camera_device').get_parameter_value().string_value
        self.smile_hold_seconds = self.get_parameter('smile_hold_seconds').value
        self.cap = cv2.VideoCapture(camera_path)

        self.timer = self.create_timer(0.2, self.process_frame)
        self.hands = mp_hands.Hands(
            max_num_hands=1,
            min_detection_confidence=0.7,
            min_tracking_confidence=0.4
        )

        self.cli = self.create_client(EmotionCommand, '/robot_emotion_command')
        while not self.cli.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('Service not available, waiting again...')
        self.smile_active = False
        self.smile_deadline = None

    def is_hand_open(self, lm):
        return lm[8].y < lm[6].y and lm[12].y < lm[10].y and \
               lm[16].y < lm[14].y and lm[20].y < lm[18].y

    def is_fist(self, lm):
        return lm[8].y > lm[6].y and lm[12].y > lm[10].y and \
               lm[16].y > lm[14].y and lm[20].y > lm[18].y

    def call_emotion_async(self, emotion):
        if not self.cli.service_is_ready():
            self.get_logger().warn('Emotion service not ready; skipping request')
            return
        request = EmotionCommand.Request()
        request.emotion = emotion
        future = self.cli.call_async(request)
        future.add_done_callback(lambda fut: self._on_emotion_response(emotion, fut))

    def _on_emotion_response(self, emotion, future):
        try:
            future.result()
            self.get_logger().info(f'Emotion service accepted: {emotion}')
        except Exception as exc:  # noqa: BLE001
            self.get_logger().error(f'Emotion service failed for {emotion}: {exc}')

    def process_frame(self):
        ret, frame = self.cap.read()
        if not ret:
            return

        rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
        results = self.hands.process(rgb)

        gesture = -1 # -1: no gesture, 0: open hand, 1: fist
        now = self.get_clock().now()

        if results.multi_hand_landmarks:
            lm = results.multi_hand_landmarks[0].landmark
            if self.is_hand_open(lm):
                gesture = 1
                if not self.smile_active:
                    self.call_emotion_async('happy')
                    self.smile_active = True
                self.smile_deadline = now + Duration(seconds=self.smile_hold_seconds)
            elif self.is_fist(lm):
                gesture = 0

        if self.smile_active and self.smile_deadline and now >= self.smile_deadline:
            self.call_emotion_async('wakeup')
            self.smile_active = False
            self.smile_deadline = None

        msg = Int8()
        msg.data = gesture
        self.publisher.publish(msg)

        audio_msg = String()
        audio_msg.data = 'greet' if gesture == 1 else ''
        self.audio_publisher.publish(audio_msg)
        self.get_logger().info(f"Published: {gesture}")

        if results.multi_hand_landmarks:
            for hand_landmarks in results.multi_hand_landmarks:
                mp_drawing.draw_landmarks(
                    frame,
                    hand_landmarks,
                    mp_hands.HAND_CONNECTIONS,
                    mp_drawing.DrawingSpec(color=(0, 255, 0), thickness=2, circle_radius=2),
                    mp_drawing.DrawingSpec(color=(0, 0, 255), thickness=2),
                )
        cv2.imshow("Hand Landmarks", frame)
        if cv2.waitKey(1) == 27:
            rclpy.shutdown()
            cv2.destroyAllWindows()


def main(args=None):
    rclpy.init(args=args)
    node = HandDetection()
    rclpy.spin(node)
    rclpy.shutdown()


if __name__ == "__main__":
    main()