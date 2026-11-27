/*
** EPITECH PROJECT, 2024
** zappy
** File description:
** Encapsulation
*/

#ifndef ENCAPSULATION_HPP_
    #define ENCAPSULATION_HPP_
    #include <sys/select.h>
    #include <fcntl.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <string>
    #include <iostream>
    #include <string>
    #include <thread>
    #include <cstring>
    #include "raylib.h"
    #include "raymath.h"
    #define BUFFER_SIZE 1024

namespace Encapsulation {
    class ServerFunction {
        public:
            ServerFunction();
            ~ServerFunction();

            int SetClient(std::string hostname, int port);
            int SocketEncapsulation(int domain, int type, int protocol);
            void ResetFdSet(fd_set &readfds, int &sockfd);
            void SelectEncapsulation(int maxfd, fd_set &readfds);
            bool VerifyEventsServer(int sockfd, fd_set &readfds);
            void RecieveMessage(char buffer[], int sockfd);
            void SetSocketTimeout(int sockfd, int seconds, int microseconds);
            void setError(bool status) {
                _error = status;
            }
            bool getError(void) {
                return _error;
            }
        protected:
        bool _error = true;
        private:
    };

    class Thread {
        public:
            template <typename Func>
            Thread(Func&& func) : thread(std::forward<Func>(func)) {}

            ~Thread() {
                if (thread.joinable()) {
                    thread.join();
                }
            }

            void join() {
                if (thread.joinable()) {
                    thread.join();
                }
            }
        protected:
        private:
            std::thread thread;
    };
};

class Vector3Wrapper {
public:
    Vector3Wrapper(float x = 0, float y = 0, float z = 0) : vec{x, y, z} {}

    float getX() const { return vec.x; }
    float getY() const { return vec.y; }
    float getZ() const { return vec.z; }

    void setX(float x) { vec.x = x; }
    void setY(float y) { vec.y = y; }
    void setZ(float z) { vec.z = z; }

    Vector3 getVector() const { return vec; }

private:
    Vector3 vec;
};

class QuaternionWrapper {
public:
    QuaternionWrapper() : quaternion{0.0f, 0.0f, 0.0f, 1.0f} {}
    QuaternionWrapper(float x, float y, float z, float w) : quaternion{x, y, z, w} {}
    QuaternionWrapper(const Quaternion& quat) : quaternion{quat} {}

    Matrix toMatrix() const { return QuaternionToMatrix(quaternion); }

private:
    Quaternion quaternion;
};

class MatrixWrapper {
public:
    MatrixWrapper() : matrix(MatrixIdentity()) {}
    MatrixWrapper(const Matrix& mat) : matrix(mat) {}

    Matrix getMatrix() const { return matrix; }

    static MatrixWrapper Scale(float x, float y, float z) {
        return MatrixWrapper(MatrixScale(x, y, z));
    }

    static MatrixWrapper Multiply(const MatrixWrapper& mat1, const MatrixWrapper& mat2) {
        return MatrixWrapper(MatrixMultiply(mat1.getMatrix(), mat2.getMatrix()));
    }

private:
    Matrix matrix;
};

class ModelWrapper {
public:
    ModelWrapper(const char* modelPath) {
        model = LoadModel(modelPath);
    }

    ~ModelWrapper() {
        UnloadModel(model);
    }

    void setTransform(const MatrixWrapper& transform) {
        model.transform = transform.getMatrix();
    }

    void draw(const Vector3Wrapper& position, float scale, Color tint) {
        DrawModel(model, position.getVector(), scale, tint);
    }

private:
    Model model;
};


#endif /* !ENCAPSULATION_HPP_ */
