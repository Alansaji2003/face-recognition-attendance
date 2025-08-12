import javax.swing.*;
import java.awt.*;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.awt.image.BufferedImage;
import java.io.*;
import java.nio.file.*;
import java.util.Set;
import java.util.concurrent.ConcurrentSkipListSet;
import javax.imageio.ImageIO;

/**
 * Face Recognition Attendance System - Java GUI
 * 
 * This class provides a Swing-based graphical user interface for the
 * face recognition attendance system. It integrates with the C++ backend
 * to provide real-time face recognition and attendance tracking.
 * 
 * @author Alan Saji
 * @version 1.0
 */
public class AttendanceTakerUI extends JFrame {

    private final JLabel cameraLabel;
    private final JTextArea attendanceArea;
    private final JButton startButton, stopButton;

    private volatile Process recognizeProcess;
    private Timer frameRefreshTimer;

    // Configuration - adjust these paths to match your setup
    private final Path basePath = Paths.get(".");  // Current directory
    private final Path attendanceFilePath = basePath.resolve("data/attendance.txt");
    private final Path frameImagePath = basePath.resolve("current_frame.jpg");
    private final Path recognizeExePath = basePath.resolve("recognize.exe");

    // in-memory set for quick membership checks and to avoid duplication
    private final Set<String> attendanceSet = new ConcurrentSkipListSet<>();


    public AttendanceTakerUI() {
        super("Face Recognition Attendance System");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(1020, 620);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout(10, 10));

        // ===== Camera feed label =====
        cameraLabel = new JLabel("No camera feed");
        cameraLabel.setPreferredSize(new Dimension(640, 480));
        cameraLabel.setBorder(BorderFactory.createLineBorder(Color.GRAY));
        cameraLabel.setHorizontalAlignment(JLabel.CENTER);
        add(cameraLabel, BorderLayout.CENTER);

        // ===== Attendance panel (title + scroll) =====
        attendanceArea = new JTextArea();
        attendanceArea.setEditable(false);
        attendanceArea.setFont(new Font("Monospaced", Font.PLAIN, 14));

// Change background and text color
        attendanceArea.setBackground(new Color(30, 30, 30)); // dark gray background
        attendanceArea.setForeground(Color.GREEN);           // green text

        JScrollPane scrollPane = new JScrollPane(attendanceArea);
        scrollPane.setPreferredSize(new Dimension(350, 480));

        JPanel attendancePanel = new JPanel(new BorderLayout());
        JLabel titleLabel = new JLabel("Attendance List", SwingConstants.CENTER);
        titleLabel.setFont(new Font("SansSerif", Font.BOLD, 16));
        titleLabel.setBorder(BorderFactory.createEmptyBorder(10, 0, 10, 0));

// Optional: Change title color
        titleLabel.setForeground(Color.BLUE); // blue title

        attendancePanel.add(titleLabel, BorderLayout.NORTH);
        attendancePanel.add(scrollPane, BorderLayout.CENTER);
        attendancePanel.setBorder(BorderFactory.createEmptyBorder(6, 6, 6, 6));

        add(attendancePanel, BorderLayout.EAST);

        // ===== Buttons =====
        JPanel buttonPanel = new JPanel();

        startButton = new JButton("Start Recognition");
        stopButton = new JButton("Stop Recognition");

// Make text larger
        Font buttonFont = new Font("Arial", Font.BOLD, 16);
        startButton.setFont(buttonFont);
        stopButton.setFont(buttonFont);

// Make buttons bigger (width, height)
        Dimension buttonSize = new Dimension(180, 50);
        startButton.setPreferredSize(buttonSize);
        stopButton.setPreferredSize(buttonSize);

        stopButton.setEnabled(false);

        buttonPanel.add(startButton);
        buttonPanel.add(stopButton);

        add(buttonPanel, BorderLayout.SOUTH);


        // Actions
        startButton.addActionListener(e -> startRecognition());
        stopButton.addActionListener(e -> stopRecognition());

        // Load existing attendance once at startup
        loadAttendanceAtStartup();

        // Window listener for graceful shutdown
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(WindowEvent e) {
                shutdown();
            }
        });
    }

    private void startRecognition() {
        if (!Files.exists(recognizeExePath)) {
            String msg = "recognize.exe not found at: " + recognizeExePath;
            JOptionPane.showMessageDialog(this, msg, "Error", JOptionPane.ERROR_MESSAGE);
            return;
        }

        try {
            // Build process (use full path as string)
            recognizeProcess = new ProcessBuilder(recognizeExePath.toString()).redirectErrorStream(false).start();

            // Thread to read stdout of recognize.exe and update attendance
            new Thread(() -> readProcessOutput(recognizeProcess)).start();

            // Monitor thread to observe unexpected process termination
            new Thread(() -> {
                try {
                    int exit = recognizeProcess.waitFor();
                    SwingUtilities.invokeLater(() -> {
                        startButton.setEnabled(true);
                        stopButton.setEnabled(false);
                        cameraLabel.setText("No camera feed");
                        if (frameRefreshTimer != null) frameRefreshTimer.stop();
                        recognizeProcess = null;
                    });
                } catch (InterruptedException ignored) {
                }
            }).start();

            // Start frame refresh timer (runs on EDT)
            frameRefreshTimer = new Timer(200, e -> refreshFrameSafely());
            frameRefreshTimer.start();

            startButton.setEnabled(false);
            stopButton.setEnabled(true);

        } catch (IOException ex) {
            JOptionPane.showMessageDialog(this, "Failed to start recognition: " + ex.getMessage(), "Error", JOptionPane.ERROR_MESSAGE);
        }
    }

    private void stopRecognition() {
        if (recognizeProcess != null) {
            if (recognizeProcess.isAlive()) {
                recognizeProcess.destroy();
                try {
                    if (!recognizeProcess.waitFor(2, java.util.concurrent.TimeUnit.SECONDS)) {
                        recognizeProcess.destroyForcibly();
                    }
                } catch (InterruptedException ignored) {
                }
            }
            recognizeProcess = null;
        }

        if (frameRefreshTimer != null) {
            frameRefreshTimer.stop();
            frameRefreshTimer = null;
        }

        SwingUtilities.invokeLater(() -> {
            startButton.setEnabled(true);
            stopButton.setEnabled(false);
            cameraLabel.setIcon(null);
            cameraLabel.setText("No camera feed");
        });
    }

    private void readProcessOutput(Process process) {
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(process.getInputStream()))) {
            String line;
            while ((line = reader.readLine()) != null) {
                String finalLine = line.trim();
                if (!finalLine.isEmpty() && isValidAttendanceEntry(finalLine)) {
                    // Update UI + file on EDT
                    SwingUtilities.invokeLater(() -> addAttendanceIfNew(finalLine));
                }
            }
        } catch (IOException e) {
            // Silent error handling - don't clutter console
        }
    }
    
    private boolean isValidAttendanceEntry(String line) {
        // Only process lines that look like attendance entries
        return line.contains(" : present on ") && 
               line.matches(".*\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2}.*");
    }

    private void addAttendanceIfNew(String entry) {
        // Here we store everything as a single string entry. You can parse name + timestamp if you want.
        if (attendanceSet.add(entry)) {
            // update UI
            attendanceArea.append(entry + "\n");
            // append to file
            appendAttendanceToFile(entry);
        }
    }

    private void loadAttendanceAtStartup() {
        try {
            if (Files.exists(attendanceFilePath)) {
                Files.lines(attendanceFilePath).forEach(line -> {
                    if (!line.isBlank()) attendanceSet.add(line.trim());
                });
                // populate textarea
                attendanceSet.forEach(name -> attendanceArea.append(name + "\n"));
            } else {
                // Ensure parent directories exist
                if (attendanceFilePath.getParent() != null) Files.createDirectories(attendanceFilePath.getParent());
                Files.createFile(attendanceFilePath);
            }
        } catch (IOException e) {
            // Silent error handling - file will be created when needed
        }
    }

    private synchronized void appendAttendanceToFile(String name) {
        // synchronized to ensure single writer at a time
        try (BufferedWriter writer = Files.newBufferedWriter(attendanceFilePath, StandardOpenOption.CREATE, StandardOpenOption.APPEND)) {
            writer.write(name);
            writer.newLine();
            writer.flush();
        } catch (IOException e) {
            // Silent error handling - don't clutter console
        }
    }

    private void refreshFrameSafely() {
        // run on EDT because Timer is Swing Timer; keep logic lightweight
        // Try to read image with small retries to avoid partial-write issues
        if (!Files.exists(frameImagePath)) {
            cameraLabel.setText("Waiting for camera image...");
            cameraLabel.setIcon(null);
            return;
        }

        BufferedImage img = null;
        // Attempt multiple reads with small pauses if necessary
        for (int attempt = 0; attempt < 4; attempt++) {
            try (InputStream is = Files.newInputStream(frameImagePath, StandardOpenOption.READ)) {
                img = ImageIO.read(is);
                if (img != null) break;
            } catch (IOException ignore) {
                // could be file-in-use or partially written; retry
            }
            try { Thread.sleep(80); } catch (InterruptedException ignored) {}
        }

        if (img != null) {
            // scale to label size preserving aspect
            int w = cameraLabel.getWidth();
            int h = cameraLabel.getHeight();
            Image scaled = img.getScaledInstance(w <= 0 ? 640 : w, h <= 0 ? 480 : h, Image.SCALE_SMOOTH);
            cameraLabel.setText("");
            cameraLabel.setIcon(new ImageIcon(scaled));
        } else {
            // keep previous image if available, or show message
            cameraLabel.setText("Unable to read current_frame.jpg");
            cameraLabel.setIcon(null);
        }
    }

    private void shutdown() {
        stopRecognition();
        // any other cleanup
    }

    public static void main(String[] args) {
        try {
            UIManager.setLookAndFeel(UIManager.getSystemLookAndFeel());
        } catch (Exception ignored) {}

        SwingUtilities.invokeLater(() -> {
            AttendanceTakerUI ui = new AttendanceTakerUI();
            ui.setVisible(true);
        });
    }
}