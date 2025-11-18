// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <iostream>

#include <gl/glew.h>

class Texture2D {

public:
  void Generate(GLuint width, GLuint height, unsigned char* data);
  void Bind() const;
public:
  Texture2D();
public:
  GLuint texture;
  GLuint width, height;
  GLuint internal_format;
  GLuint image_format;
  GLuint wrap_s;
  GLuint wrap_t;
  GLuint filter_min;
  GLuint filter_max;
};
